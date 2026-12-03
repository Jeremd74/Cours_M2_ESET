#ifndef __app_ds18b20_h__
#define __app_ds18b20_h__

/*------------------Include des librairies------------------*/
#include "app_wrapper.h"   /* accès aux composants et à la carte uniquement via le wrapper */
#include <stdint.h>

/*------------------Définitions------------------*/
#define APP_NB_SENSORS          2       /* nombre de sondes sur le bus */
#define APP_DEBOUNCE_MS         200     /* anti-rebond du bouton USER */

/* Plages de fonctionnement [bas ; haut] en °C de chaque sonde.
 * Hors plage = en dessous du seuil bas OU au-dessus du seuil haut
 * (une sonde en erreur de lecture compte comme hors plage). */
#define APP_S1_TEMP_LOW         17.0f
#define APP_S1_TEMP_HIGH        28.0f
#define APP_S2_TEMP_LOW         17.0f
#define APP_S2_TEMP_HIGH        28.0f

/* Clignotement de la LED : durée entre deux changements d'état */
#define APP_BLINK_S1_MS         1000    /* Capteur_1 seul hors plage */
#define APP_BLINK_S2_MS         100     /* Capteur_2 seul hors plage */

/*------------------Définition des types------------------*/
typedef enum{
  APP_LED_OFF = 0,      /* les 2 sondes dans leur plage */
  APP_LED_BLINK_S1,     /* Capteur_1 seul hors plage : APP_BLINK_S1_MS */
  APP_LED_BLINK_S2,     /* Capteur_2 seul hors plage : APP_BLINK_S2_MS */
  APP_LED_ON            /* les 2 sondes hors plage : fixe */
} APP_LED_MODE;

/*------------------Définition des fonctions------------------*/

/**
 * @brief Setup des sondes (bloquant) : délègue toutes les étapes à la lib
 *        du capteur, en lui fournissant l'attente du bouton et printf.
 *        À appeler après BSP_PB_Init(BUTTON_USER, BUTTON_MODE_EXTI).
 * @param bus bus partagé par les sondes
 */
void APP_InitSensor(APP_WRAP_SENSOR_BUS* bus);

/**
 * @brief Un cycle : lit Capteur_1 puis Capteur_2, affiche les 2 températures,
 *        teste les seuils et met à jour le mode de la LED.
 *        À appeler dans la boucle infinie (~1,5 s par cycle).
 */
void APP_Process(void);

/**
 * @brief Attend un appui sur le bouton USER (flag levé par l'interruption EXTI),
 *        puis attend son relâchement. Sert de callback d'attente au setup.
 */
void APP_WaitButton(void);

/**
 * @brief Change le mode de la LED (appliqué par l'IT SysTick)
 */
void APP_SetLedMode(APP_LED_MODE mode);

#endif
