#ifndef __spi_h__
#define __spi_h__

/*------------------Include des librairies------------------*/
#include "spi_wrapper.h"   /* accès au matériel uniquement via le wrapper */
#include <stdint.h>

/*------------------Définition des fonctions------------------*/

/**
 * @brief Envoie un octet et renvoie l'octet reçu en même temps (full duplex)
 * @param spiData octet à envoyer
 * @return octet reçu
 */
uint8_t SPI1_transmitReceive(uint8_t spiData);

/**
 * @brief Sélectionne l'esclave (SS à 0)
 */
void SPI1_ResetSS(void);

/**
 * @brief Désélectionne l'esclave (SS à 1)
 */
void SPI1_SetSS(void);

#endif
