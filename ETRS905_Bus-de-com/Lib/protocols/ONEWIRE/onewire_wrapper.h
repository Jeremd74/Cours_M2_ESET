#ifndef __onewire_wrapper_h__
#define __onewire_wrapper_h__

/* Wrapper ONEWIRE -> low level (GPIO + TIMER)
 * Seul fichier du protocole 1-Wire qui connaît les librairies low level.
 * Pour changer de librairie GPIO/TIMER, on ne modifie que ce fichier. */

/*------------------Include des librairies------------------*/
#include "gpio.h"
#include "timer.h"
#include <stdint.h>

/*------------------Types------------------*/
typedef GPIO_TypeDef ONEWIRE_WRAP_PORT;     /* port de la broche du bus */

/*------------------Broche (open-drain + pull-up)------------------*/
#define ONEWIRE_WRAP_PinLow(port, pin)      GPIO_ResetPin((port), (pin))    /* tire la ligne à 0 */
#define ONEWIRE_WRAP_PinRelease(port, pin)  GPIO_SetPin((port), (pin))      /* relâche (pull-up -> 1) */
#define ONEWIRE_WRAP_PinRead(port, pin)     GPIO_ReadPin((port), (pin))     /* 1 si niveau haut */

/*------------------Temporisations------------------*/
#define ONEWIRE_WRAP_TimerInit()            TIMER_Init()
#define ONEWIRE_WRAP_DelayUs(us)            delay_us(us)
#define ONEWIRE_WRAP_DelayMs(ms)            delay_ms(ms)

#endif
