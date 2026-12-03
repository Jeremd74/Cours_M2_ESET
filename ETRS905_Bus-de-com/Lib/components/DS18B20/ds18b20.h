#ifndef __ds18b20_h__
#define __ds18b20_h__

/*------------------Include des librairies------------------*/
#include "ds18b20_wrapper.h"   /* accès au protocole uniquement via le wrapper (fournit DS18B20_BUS) */
#include <stdint.h>

/*------------------Définitions------------------*/
#define DS18B20_CMD_READ_ROM        0x33
#define DS18B20_CMD_MATCH_ROM       0x55
#define DS18B20_CMD_SKIP_ROM        0xCC
#define DS18B20_CMD_CONVERT_T       0x44
#define DS18B20_CMD_READ_SCRATCHPAD 0xBE

#define DS18B20_FAMILY_CODE         0x28    /* octet 0 de l'adresse ROM */
#define DS18B20_ROM_SIZE            8       /* adresse ROM : 8 octets */
#define DS18B20_SCRATCHPAD_SIZE     9       /* scratchpad : 8 octets + CRC */
#define DS18B20_CONVERSION_MS       750     /* temps de conversion max en 12 bits */

/* Valeur renvoyée si la sonde ne répond pas */
#define DS18B20_ERROR_TEMP          (-1000.0f)

/* Codes retour de DS18B20_ReadRom */
#define DS18B20_OK                  0
#define DS18B20_ERR_NO_PRESENCE     1       /* aucune sonde sur le bus */
#define DS18B20_ERR_CRC             2       /* CRC faux (souvent : plusieurs sondes branchées) */
#define DS18B20_ERR_FAMILY          3       /* le composant n'est pas un DS18B20 */
#define DS18B20_ERR_PARAM           4       /* paramètre invalide (nb de sondes, callback NULL) */

/* Nombre max de sondes mémorisées par DS18B20_InitSensors */
#define DS18B20_MAX_SENSORS         4

/*------------------Définition des types------------------*/

/* Callback fourni par l'application : bloque jusqu'à la validation de
 * l'utilisateur (ex : appui sur un bouton). */
typedef void (*DS18B20_WAIT_FN)(void);

/* Callback fourni par l'application : affichage formaté, même signature
 * que printf (on peut donc passer printf directement). */
typedef int (*DS18B20_PRINT_FN)(const char* format, ...);

/*------------------Définition des fonctions------------------*/

/**
 * @brief Setup interactif de plusieurs sondes sur le même bus (bloquant) :
 *        pour chaque sonde i : "branchez UNIQUEMENT Capteur_i" -> attente
 *        -> lecture et mémorisation de son adresse (recommence en cas d'erreur
 *        ou d'adresse déjà connue), puis "branchez les N capteurs" -> attente.
 *        Initialise aussi le bus.
 * @param bus bus partagé par les sondes
 * @param nbSensors nombre de sondes (1..DS18B20_MAX_SENSORS)
 * @param waitUser callback d'attente de validation utilisateur
 * @param print callback d'affichage (type printf)
 * @return DS18B20_OK, ou DS18B20_ERR_PARAM si paramètre invalide
 */
uint8_t DS18B20_InitSensors(DS18B20_BUS* bus, uint8_t nbSensors,
                            DS18B20_WAIT_FN waitUser, DS18B20_PRINT_FN print);

/**
 * @brief Lit la température d'une sonde mémorisée par DS18B20_InitSensors
 *        (conversion 12 bits, bloquant ~750 ms).
 * @param index numéro de la sonde, de 1 à nbSensors (Capteur_1 = 1)
 * @return température en °C, ou DS18B20_ERROR_TEMP (sonde absente,
 *         CRC faux ou index invalide)
 */
float DS18B20_GetTemp(uint8_t index);

/**
 * @brief Initialise le bus de la sonde (à appeler une fois au démarrage)
 * @param bus bus de la sonde
 */
void DS18B20_Init(DS18B20_BUS* bus);

/**
 * @brief Lance une conversion (12 bits, ~750 ms) et lit la température.
 *        Une seule sonde sur le bus (commande SKIP ROM).
 * @param bus bus de la sonde
 * @return température en °C, ou DS18B20_ERROR_TEMP si pas de présence
 */
float DS18B20_GetTemperature(DS18B20_BUS* bus);

/**
 * @brief Lit l'adresse ROM 64 bits de la sonde (commande READ ROM).
 *        Il ne doit y avoir QU'UNE sonde sur le bus, sinon les réponses
 *        se superposent et le CRC est faux.
 * @param bus bus de la sonde
 * @param rom tableau de DS18B20_ROM_SIZE octets rempli avec l'adresse
 * @return DS18B20_OK, DS18B20_ERR_NO_PRESENCE, DS18B20_ERR_CRC ou DS18B20_ERR_FAMILY
 */
uint8_t DS18B20_ReadRom(DS18B20_BUS* bus, uint8_t rom[DS18B20_ROM_SIZE]);

/**
 * @brief Lance une conversion (12 bits, ~750 ms) et lit la température
 *        de la sonde d'adresse "rom" (commande MATCH ROM).
 *        Plusieurs sondes peuvent partager le bus.
 * @param bus bus des sondes
 * @param rom adresse ROM de la sonde (DS18B20_ROM_SIZE octets)
 * @return température en °C, ou DS18B20_ERROR_TEMP si pas de présence
 *         ou CRC du scratchpad faux (sonde absente / débranchée)
 */
float DS18B20_GetTemperatureAddr(DS18B20_BUS* bus, const uint8_t rom[DS18B20_ROM_SIZE]);

/**
 * @brief Calcule le CRC 8 bits Dallas/Maxim (X^8 + X^5 + X^4 + 1)
 * @param data octets à contrôler
 * @param len nombre d'octets
 * @return CRC calculé
 */
uint8_t DS18B20_Crc8(const uint8_t* data, uint8_t len);

#endif
