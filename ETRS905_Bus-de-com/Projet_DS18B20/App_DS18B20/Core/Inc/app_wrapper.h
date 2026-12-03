#ifndef __app_wrapper_h__
#define __app_wrapper_h__

/* Wrapper APP -> composants (DS18B20) + carte (BSP Nucleo / HAL)
 * Seul fichier de l'application qui connaît les librairies composant et carte.
 * Pour changer de capteur de température ou de carte, on ne modifie que ce fichier. */

/*------------------Include des librairies------------------*/
#include "ds18b20.h"
#include "main.h"           /* HAL + BSP Nucleo (bouton USER, LED2) */
#include <stdint.h>

/*==================Capteur de température==================*/

/*------------------Types------------------*/
typedef DS18B20_BUS APP_WRAP_SENSOR_BUS;    /* bus partagé par les sondes */

/*------------------Constantes------------------*/
#define APP_WRAP_SENSOR_ERROR_TEMP              DS18B20_ERROR_TEMP      /* lecture en erreur */
#define APP_WRAP_SENSOR_OK                      DS18B20_OK

/*------------------Fonctions------------------*/
/* Setup interactif : (bus, nb de sondes, callback d'attente, callback type printf) */
#define APP_WRAP_SensorInitAll(bus, nb, waitFn, printFn) \
                                                DS18B20_InitSensors((bus), (nb), (waitFn), (printFn))
/* Température de la sonde index (1 = Capteur_1) */
#define APP_WRAP_SensorGetTemp(index)           DS18B20_GetTemp(index)

/*==================Carte (Nucleo-F446RE)==================*/

/*------------------Bouton USER (PC13, actif à l'état bas)------------------*/
#define APP_WRAP_BUTTON_PIN                 USER_BUTTON_PIN
#define APP_WRAP_ButtonIsPressed()          (BSP_PB_GetState(BUTTON_USER) == 0U)

/* Nom du callback d'interruption appelé par le driver de la carte :
 * app_ds18b20.c définit "void APP_WRAP_BUTTON_IRQ_CALLBACK(uint16_t pin)" */
#define APP_WRAP_BUTTON_IRQ_CALLBACK        HAL_GPIO_EXTI_Callback

/*------------------LED------------------*/
#define APP_WRAP_LedOn()                    BSP_LED_On(LED2)
#define APP_WRAP_LedOff()                   BSP_LED_Off(LED2)
#define APP_WRAP_LedToggle()                BSP_LED_Toggle(LED2)

/*------------------Temps------------------*/
#define APP_WRAP_GetTickMs()                HAL_GetTick()
#define APP_WRAP_DelayMs(ms)                HAL_Delay(ms)

/* Nom du callback appelé toutes les 1 ms par l'IT SysTick
 * (SysTick_Handler -> HAL_SYSTICK_IRQHandler -> HAL_SYSTICK_Callback) :
 * app_ds18b20.c définit "void APP_WRAP_TICK_1MS_CALLBACK(void)" */
#define APP_WRAP_TICK_1MS_CALLBACK          HAL_SYSTICK_Callback

#endif
