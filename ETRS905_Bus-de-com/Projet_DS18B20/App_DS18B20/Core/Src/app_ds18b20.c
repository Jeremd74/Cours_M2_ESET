#include "app_ds18b20.h"
#include <stdio.h>

/*------------------Variables globales------------------*/

/* Flag levé par l'interruption du bouton USER */
static volatile uint8_t  g_ui8_buttonFlag = 0;
static volatile uint32_t g_ui32_lastPressTick = 0;

/* Mode de la LED, écrit par APP_Process, appliqué par l'IT SysTick */
static volatile APP_LED_MODE g_ledMode = APP_LED_OFF;

/*------------------Interruptions------------------*/

/* Callback appelé par le driver de la carte à chaque front descendant
 * du bouton USER (actif à l'état bas : front descendant = appui).
 * Son vrai nom est fixé par APP_WRAP_BUTTON_IRQ_CALLBACK (app_wrapper.h). */
void APP_WRAP_BUTTON_IRQ_CALLBACK(uint16_t GPIO_Pin) {
  if(GPIO_Pin != APP_WRAP_BUTTON_PIN) return;

  uint32_t l_ui32_now = APP_WRAP_GetTickMs();
  if((l_ui32_now - g_ui32_lastPressTick) < APP_DEBOUNCE_MS) return;   /* rebond */

  g_ui32_lastPressTick = l_ui32_now;
  g_ui8_buttonFlag = 1;
}

/* Callback appelé toutes les 1 ms par l'IT SysTick : pilote la LED
 * indépendamment des lectures bloquantes (~750 ms par sonde).
 * Son vrai nom est fixé par APP_WRAP_TICK_1MS_CALLBACK (app_wrapper.h). */
void APP_WRAP_TICK_1MS_CALLBACK(void) {
  static uint32_t     l_ui32_count = 0;
  static APP_LED_MODE l_lastMode = APP_LED_OFF;
  APP_LED_MODE        l_mode = g_ledMode;
  uint32_t            l_ui32_period = 0;

  if(l_mode != l_lastMode){             /* changement de mode : on repart de zéro */
    l_lastMode = l_mode;
    l_ui32_count = 0;
    if(l_mode == APP_LED_OFF) APP_WRAP_LedOff();
    else APP_WRAP_LedOn();              /* ON fixe, ou début d'un clignotement */
  }

  if(l_mode == APP_LED_BLINK_S1) l_ui32_period = APP_BLINK_S1_MS;
  else if(l_mode == APP_LED_BLINK_S2) l_ui32_period = APP_BLINK_S2_MS;
  else return;                          /* OFF / ON : rien à faire */

  if(++l_ui32_count >= l_ui32_period){
    l_ui32_count = 0;
    APP_WRAP_LedToggle();
  }
}

/*------------------Fonctions internes------------------*/

/* 1 si la température est hors de [low ; high] ou en erreur de lecture */
static uint8_t APP_IsOutOfRange(float temp, float low, float high) {
  if(temp == APP_WRAP_SENSOR_ERROR_TEMP) return 1;
  return ((temp < low) || (temp > high)) ? 1 : 0;
}

static void APP_PrintTemp(uint8_t index, float temp, uint8_t outOfRange) {
  if(temp == APP_WRAP_SENSOR_ERROR_TEMP){
    printf("Capteur_%u : erreur de lecture (sonde absente ?)\r\n", (unsigned)index);
  }
  else{
    printf("Capteur_%u : %.2f C%s\r\n", (unsigned)index, temp, outOfRange ? "  [HORS SEUIL]" : "");
  }
}

/*------------------Déclaration des fonctions------------------*/

void APP_WaitButton(void) {
  g_ui8_buttonFlag = 0;                 /* on oublie les appuis précédents */
  while(!g_ui8_buttonFlag){
  }

  /* Attente du relâchement pour ne pas compter les rebonds */
  while(APP_WRAP_ButtonIsPressed()){
  }
  APP_WRAP_DelayMs(50);
  g_ui8_buttonFlag = 0;
}

void APP_SetLedMode(APP_LED_MODE mode) {
  g_ledMode = mode;
}

void APP_InitSensor(APP_WRAP_SENSOR_BUS* bus) {
  APP_SetLedMode(APP_LED_OFF);
  if(APP_WRAP_SensorInitAll(bus, APP_NB_SENSORS, APP_WaitButton, printf) != APP_WRAP_SENSOR_OK){
    printf("Erreur : parametres du setup des sondes invalides\r\n");
    APP_SetLedMode(APP_LED_ON);
    while(1){
    }
  }
}

void APP_Process(void) {
  /* Lecture à tour de rôle (~750 ms de conversion par sonde) */
  float l_f_temp1 = APP_WRAP_SensorGetTemp(1);
  float l_f_temp2 = APP_WRAP_SensorGetTemp(2);

  /* Test des seuils */
  uint8_t l_ui8_out1 = APP_IsOutOfRange(l_f_temp1, APP_S1_TEMP_LOW, APP_S1_TEMP_HIGH);
  uint8_t l_ui8_out2 = APP_IsOutOfRange(l_f_temp2, APP_S2_TEMP_LOW, APP_S2_TEMP_HIGH);

  if(l_ui8_out1 && l_ui8_out2) APP_SetLedMode(APP_LED_ON);
  else if(l_ui8_out1)          APP_SetLedMode(APP_LED_BLINK_S1);
  else if(l_ui8_out2)          APP_SetLedMode(APP_LED_BLINK_S2);
  else                         APP_SetLedMode(APP_LED_OFF);

  /* Affichage */
  APP_PrintTemp(1, l_f_temp1, l_ui8_out1);
  APP_PrintTemp(2, l_f_temp2, l_ui8_out2);
  printf("\r\n");
}
