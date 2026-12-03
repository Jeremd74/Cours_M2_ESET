#include "ds18b20.h"
#include <stddef.h>
#include <string.h>

/*------------------Variables globales------------------*/
/* Sondes mémorisées par DS18B20_InitSensors */
static DS18B20_BUS* g_sensorsBus = NULL;
static uint8_t      g_ui8_nbSensors = 0;
static uint8_t      g_ui8_roms[DS18B20_MAX_SENSORS][DS18B20_ROM_SIZE];

/*------------------Déclaration des fonctions------------------*/

void DS18B20_Init(DS18B20_BUS* bus) {
    DS18B20_WRAP_Init(bus);
}

float DS18B20_GetTemperature(DS18B20_BUS* bus) {
    /* Lancement de la conversion */
    if(!DS18B20_WRAP_Reset(bus)) return DS18B20_ERROR_TEMP;
    DS18B20_WRAP_WriteByte(bus, DS18B20_CMD_SKIP_ROM);
    DS18B20_WRAP_WriteByte(bus, DS18B20_CMD_CONVERT_T);
    DS18B20_WRAP_DelayMs(DS18B20_CONVERSION_MS);

    /* Lecture du scratchpad */
    if(!DS18B20_WRAP_Reset(bus)) return DS18B20_ERROR_TEMP;
    DS18B20_WRAP_WriteByte(bus, DS18B20_CMD_SKIP_ROM);
    DS18B20_WRAP_WriteByte(bus, DS18B20_CMD_READ_SCRATCHPAD);

    uint8_t l_ui8_lsb = DS18B20_WRAP_ReadByte(bus);     /* octet 0 : LSB */
    uint8_t l_ui8_msb = DS18B20_WRAP_ReadByte(bus);     /* octet 1 : MSB */
    DS18B20_WRAP_Reset(bus);            /* on arrête la lecture du scratchpad */

    /* Valeur signée en complément à 2, résolution 1/16 °C */
    int16_t l_i16_raw = (int16_t)(((uint16_t)l_ui8_msb << 8) | l_ui8_lsb);
    return (float)l_i16_raw * 0.0625f;
}

uint8_t DS18B20_Crc8(const uint8_t* data, uint8_t len) {
    uint8_t l_ui8_crc = 0;

    for(uint8_t i = 0; i < len; i++){
        uint8_t l_ui8_byte = data[i];
        for(uint8_t j = 0; j < 8; j++){
            uint8_t l_ui8_mix = (l_ui8_crc ^ l_ui8_byte) & 0x01;
            l_ui8_crc >>= 1;
            if(l_ui8_mix) l_ui8_crc ^= 0x8C;    /* polynôme 0x31 inversé (LSB en premier) */
            l_ui8_byte >>= 1;
        }
    }
    return l_ui8_crc;
}

uint8_t DS18B20_ReadRom(DS18B20_BUS* bus, uint8_t rom[DS18B20_ROM_SIZE]) {
    if(!DS18B20_WRAP_Reset(bus)) return DS18B20_ERR_NO_PRESENCE;
    DS18B20_WRAP_WriteByte(bus, DS18B20_CMD_READ_ROM);

    /* octet 0 : code famille, octets 1..6 : n° de série, octet 7 : CRC */
    for(uint8_t i = 0; i < DS18B20_ROM_SIZE; i++){
        rom[i] = DS18B20_WRAP_ReadByte(bus);
    }

    if(DS18B20_Crc8(rom, DS18B20_ROM_SIZE - 1) != rom[DS18B20_ROM_SIZE - 1]) return DS18B20_ERR_CRC;
    if(rom[0] != DS18B20_FAMILY_CODE) return DS18B20_ERR_FAMILY;
    return DS18B20_OK;
}

/* Reset + MATCH ROM : seule la sonde d'adresse "rom" écoute la suite */
static uint8_t DS18B20_Select(DS18B20_BUS* bus, const uint8_t rom[DS18B20_ROM_SIZE]) {
    if(!DS18B20_WRAP_Reset(bus)) return 0;
    DS18B20_WRAP_WriteByte(bus, DS18B20_CMD_MATCH_ROM);
    for(uint8_t i = 0; i < DS18B20_ROM_SIZE; i++){
        DS18B20_WRAP_WriteByte(bus, rom[i]);
    }
    return 1;
}

float DS18B20_GetTemperatureAddr(DS18B20_BUS* bus, const uint8_t rom[DS18B20_ROM_SIZE]) {
    uint8_t l_ui8_scratchpad[DS18B20_SCRATCHPAD_SIZE];

    /* Lancement de la conversion sur la sonde sélectionnée */
    if(!DS18B20_Select(bus, rom)) return DS18B20_ERROR_TEMP;
    DS18B20_WRAP_WriteByte(bus, DS18B20_CMD_CONVERT_T);
    DS18B20_WRAP_DelayMs(DS18B20_CONVERSION_MS);

    /* Lecture complète du scratchpad (9 octets) */
    if(!DS18B20_Select(bus, rom)) return DS18B20_ERROR_TEMP;
    DS18B20_WRAP_WriteByte(bus, DS18B20_CMD_READ_SCRATCHPAD);
    for(uint8_t i = 0; i < DS18B20_SCRATCHPAD_SIZE; i++){
        l_ui8_scratchpad[i] = DS18B20_WRAP_ReadByte(bus);
    }

    /* Si la sonde adressée est absente, personne ne répond : on lit des 0xFF
     * et le CRC est faux. L'autre sonde suffit à donner l'impulsion de présence,
     * c'est donc le CRC qui détecte l'absence. */
    if(DS18B20_Crc8(l_ui8_scratchpad, DS18B20_SCRATCHPAD_SIZE - 1) != l_ui8_scratchpad[DS18B20_SCRATCHPAD_SIZE - 1]){
        return DS18B20_ERROR_TEMP;
    }

    /* Valeur signée en complément à 2, résolution 1/16 °C */
    int16_t l_i16_raw = (int16_t)(((uint16_t)l_ui8_scratchpad[1] << 8) | l_ui8_scratchpad[0]);
    return (float)l_i16_raw * 0.0625f;
}

/*------------------Setup multi-sondes------------------*/

static void DS18B20_PrintRom(DS18B20_PRINT_FN print, const uint8_t rom[DS18B20_ROM_SIZE]) {
    for(uint8_t i = 0; i < DS18B20_ROM_SIZE; i++){
        print("%02X%s", (unsigned)rom[i], (i < DS18B20_ROM_SIZE - 1) ? "-" : "");
    }
}

/* Renvoie le numéro (1..) de la sonde déjà mémorisée ayant cette adresse, 0 sinon */
static uint8_t DS18B20_FindRom(const uint8_t rom[DS18B20_ROM_SIZE], uint8_t nbKnown) {
    for(uint8_t i = 0; i < nbKnown; i++){
        if(memcmp(g_ui8_roms[i], rom, DS18B20_ROM_SIZE) == 0) return (uint8_t)(i + 1);
    }
    return 0;
}

/* Étape "brancher la sonde index seule" : recommence jusqu'à une adresse valide et nouvelle */
static void DS18B20_LearnSensor(uint8_t index, DS18B20_WAIT_FN waitUser, DS18B20_PRINT_FN print) {
    uint8_t* l_p_rom = g_ui8_roms[index - 1];

    for(;;){
        print("\r\n[Etape %u/%u]\r\n>> Branchez UNIQUEMENT Capteur_%u puis appuyez sur le bouton\r\n",
              (unsigned)index, (unsigned)(g_ui8_nbSensors + 1), (unsigned)index);
        waitUser();

        uint8_t l_ui8_status = DS18B20_ReadRom(g_sensorsBus, l_p_rom);
        if(l_ui8_status == DS18B20_OK){
            uint8_t l_ui8_dup = DS18B20_FindRom(l_p_rom, (uint8_t)(index - 1));
            if(l_ui8_dup == 0){
                print("   Capteur_%u : adresse ", (unsigned)index);
                DS18B20_PrintRom(print, l_p_rom);
                print("\r\n");
                return;
            }
            print("   Erreur : meme adresse que Capteur_%u, debranchez-le\r\n", (unsigned)l_ui8_dup);
        }
        else if(l_ui8_status == DS18B20_ERR_NO_PRESENCE){
            print("   Erreur : aucune sonde detectee (cablage, pull-up 4,7 kOhm ?)\r\n");
        }
        else if(l_ui8_status == DS18B20_ERR_CRC){
            print("   Erreur : CRC faux (une seule sonde doit etre branchee)\r\n");
        }
        else{
            print("   Erreur : le composant n'est pas un DS18B20\r\n");
        }
        print("   On recommence.\r\n");
    }
}

uint8_t DS18B20_InitSensors(DS18B20_BUS* bus, uint8_t nbSensors,
                            DS18B20_WAIT_FN waitUser, DS18B20_PRINT_FN print) {
    if((bus == NULL) || (waitUser == NULL) || (print == NULL)) return DS18B20_ERR_PARAM;
    if((nbSensors == 0) || (nbSensors > DS18B20_MAX_SENSORS)) return DS18B20_ERR_PARAM;

    g_sensorsBus    = bus;
    g_ui8_nbSensors = nbSensors;
    DS18B20_Init(bus);

    print("\r\n=== %u x DS18B20 sur le meme bus 1-Wire ===\r\n", (unsigned)nbSensors);

    /* Étapes 1..N : une sonde à la fois */
    for(uint8_t i = 1; i <= nbSensors; i++){
        DS18B20_LearnSensor(i, waitUser, print);
    }

    /* Dernière étape : toutes les sondes ensemble */
    print("\r\n[Etape %u/%u]\r\n>> Branchez les %u capteurs puis appuyez sur le bouton pour lancer l'app\r\n",
          (unsigned)(nbSensors + 1), (unsigned)(nbSensors + 1), (unsigned)nbSensors);
    waitUser();
    print("\r\n=== Lancement de la lecture ===\r\n");
    return DS18B20_OK;
}

float DS18B20_GetTemp(uint8_t index) {
    if((index == 0) || (index > g_ui8_nbSensors)) return DS18B20_ERROR_TEMP;
    return DS18B20_GetTemperatureAddr(g_sensorsBus, g_ui8_roms[index - 1]);
}
