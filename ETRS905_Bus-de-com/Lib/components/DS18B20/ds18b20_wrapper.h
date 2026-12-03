#ifndef __ds18b20_wrapper_h__
#define __ds18b20_wrapper_h__

/* Wrapper DS18B20 -> protocole 1-Wire
 * Seul fichier du composant DS18B20 qui connaît la librairie 1-Wire.
 * Pour changer de librairie 1-Wire (bit-banging, UART, DS2482...),
 * on ne modifie que ce fichier. */

/*------------------Include des librairies------------------*/
#include "onewire.h"
#include <stdint.h>

/*------------------Types------------------*/
typedef ONEWIRE_PINOUT DS18B20_BUS;         /* description du bus de la sonde */

/*------------------Fonctions du bus------------------*/
#define DS18B20_WRAP_Init(bus)              ONEWIRE_Init(bus)
#define DS18B20_WRAP_Reset(bus)             ONEWIRE_Reset(bus)              /* 1 si présence */
#define DS18B20_WRAP_WriteByte(bus, data)   ONEWIRE_WriteByte((bus), (data))
#define DS18B20_WRAP_ReadByte(bus)          ONEWIRE_ReadByte(bus)
#define DS18B20_WRAP_DelayMs(ms)            ONEWIRE_DelayMs(ms)

#endif
