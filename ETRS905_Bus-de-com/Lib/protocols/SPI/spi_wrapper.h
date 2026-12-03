#ifndef __spi_wrapper_h__
#define __spi_wrapper_h__

/* Wrapper SPI -> low level (GPIO + registres du périphérique SPI)
 * Seul fichier du protocole SPI qui connaît le matériel STM32.
 * Pour changer de périphérique, de broche SS ou de librairie GPIO,
 * on ne modifie que ce fichier. */

/*------------------Include des librairies------------------*/
#include "gpio.h"
#include <stdint.h>

/*------------------Configuration matérielle------------------*/
#define SPI_WRAP_INSTANCE           SPI1        /* périphérique SPI utilisé */
#define SPI_WRAP_SS_PORT            GPIOB       /* broche Slave Select : PB6 */
#define SPI_WRAP_SS_PIN             6           /* numéro de broche, pas le masque */

/*------------------Broche Slave Select------------------*/
#define SPI_WRAP_SsLow()            GPIO_ResetPin(SPI_WRAP_SS_PORT, SPI_WRAP_SS_PIN)
#define SPI_WRAP_SsHigh()           GPIO_SetPin(SPI_WRAP_SS_PORT, SPI_WRAP_SS_PIN)

/*------------------Registres du périphérique SPI------------------*/
#define SPI_WRAP_IsTxEmpty()        ((SPI_WRAP_INSTANCE->SR & SPI_SR_TXE) != 0U)
#define SPI_WRAP_IsRxNotEmpty()     ((SPI_WRAP_INSTANCE->SR & SPI_SR_RXNE) != 0U)
#define SPI_WRAP_WriteData(data)    (SPI_WRAP_INSTANCE->DR = (data))
#define SPI_WRAP_ReadData()         ((uint8_t)SPI_WRAP_INSTANCE->DR)

#endif
