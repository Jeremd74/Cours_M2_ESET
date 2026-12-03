#ifndef __sx1272_h__
#define __sx1272_h__

/*------------------Include des librairies------------------*/
#include "sx1272_wrapper.h"   /* accès au protocole uniquement via le wrapper */
#include <stdint.h>

/*------------------Définitions------------------*/
#define SX1272_WRITE_BIT    0x80    /* bit 7 de l'adresse à 1 : écriture */
#define SX1272_ADDR_MASK    0x7F    /* bit 7 de l'adresse à 0 : lecture */

/*------------------Définition des fonctions------------------*/

/**
 * @brief Écrit un registre du SX1272
 * @param regAddr adresse du registre (7 bits)
 * @param regData valeur à écrire
 */
void SX1272_WriteReg(uint8_t regAddr, uint8_t regData);

/**
 * @brief Lit un registre du SX1272
 * @param regAddr adresse du registre (7 bits)
 * @return valeur du registre
 */
uint8_t SX1272_ReadReg(uint8_t regAddr);

#endif
