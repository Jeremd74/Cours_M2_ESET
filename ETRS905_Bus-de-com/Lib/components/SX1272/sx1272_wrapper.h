#ifndef __sx1272_wrapper_h__
#define __sx1272_wrapper_h__

/* Wrapper SX1272 -> protocole SPI
 * Seul fichier du composant SX1272 qui connaît la librairie SPI.
 * Pour changer de librairie SPI (ou d'instance SPI), on ne modifie que ce fichier. */

/*------------------Include des librairies------------------*/
#include "spi.h"
#include <stdint.h>

/*------------------Fonctions du bus------------------*/
#define SX1272_WRAP_Select()            SPI1_ResetSS()              /* NSS à 0 */
#define SX1272_WRAP_Deselect()          SPI1_SetSS()                /* NSS à 1 */
#define SX1272_WRAP_Transfer(data)      SPI1_transmitReceive(data)  /* envoie / reçoit 1 octet */

#endif
