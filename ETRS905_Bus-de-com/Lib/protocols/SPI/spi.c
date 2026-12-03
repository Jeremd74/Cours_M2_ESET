#include "spi.h"

/*------------------Déclaration des fonctions------------------*/

uint8_t SPI1_transmitReceive(uint8_t spiData) {
    while(!SPI_WRAP_IsTxEmpty());       /* registre d'émission libre */
    SPI_WRAP_WriteData(spiData);
    while(!SPI_WRAP_IsRxNotEmpty());    /* octet reçu (transfert terminé) */
    return SPI_WRAP_ReadData();
}

void SPI1_ResetSS(void) {
    SPI_WRAP_SsLow();
}

void SPI1_SetSS(void) {
    SPI_WRAP_SsHigh();
}
