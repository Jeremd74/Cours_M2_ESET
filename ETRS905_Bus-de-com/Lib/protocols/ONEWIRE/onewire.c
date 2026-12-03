#include "onewire.h"

/* Convention (sortie open-drain + pull-up) :
 *   ONEWIRE_WRAP_PinLow     -> le maître tire la ligne à 0
 *   ONEWIRE_WRAP_PinRelease -> le maître relâche la ligne (la pull-up la remonte à 1) */

/*------------------Déclaration des fonctions------------------*/

void ONEWIRE_Init(ONEWIRE_PINOUT* oneWire_Pinout) {
  ONEWIRE_WRAP_TimerInit();
  ONEWIRE_WRAP_PinRelease(oneWire_Pinout->port, oneWire_Pinout->pin);
}

uint8_t ONEWIRE_Reset(ONEWIRE_PINOUT* oneWire_Pinout) {
  uint8_t l_ui8_presence;

  ONEWIRE_WRAP_PinLow(oneWire_Pinout->port, oneWire_Pinout->pin);       /* reset : 0 pendant 480 µs */
  ONEWIRE_WRAP_DelayUs(480);
  ONEWIRE_WRAP_PinRelease(oneWire_Pinout->port, oneWire_Pinout->pin);   /* relâche */
  ONEWIRE_WRAP_DelayUs(70);

  /* L'esclave signale sa présence en tirant la ligne à 0 */
  l_ui8_presence = ONEWIRE_WRAP_PinRead(oneWire_Pinout->port, oneWire_Pinout->pin) ? 0 : 1;
  ONEWIRE_WRAP_DelayUs(410);
  return l_ui8_presence;
}

void ONEWIRE_Write0(ONEWIRE_PINOUT* oneWire_Pinout) {
  ONEWIRE_WRAP_PinLow(oneWire_Pinout->port, oneWire_Pinout->pin);
  ONEWIRE_WRAP_DelayUs(60);
  ONEWIRE_WRAP_PinRelease(oneWire_Pinout->port, oneWire_Pinout->pin);
  ONEWIRE_WRAP_DelayUs(10);
}

void ONEWIRE_Write1(ONEWIRE_PINOUT* oneWire_Pinout) {
  ONEWIRE_WRAP_PinLow(oneWire_Pinout->port, oneWire_Pinout->pin);
  ONEWIRE_WRAP_DelayUs(6);
  ONEWIRE_WRAP_PinRelease(oneWire_Pinout->port, oneWire_Pinout->pin);
  ONEWIRE_WRAP_DelayUs(64);
}

uint8_t ONEWIRE_ReadBit(ONEWIRE_PINOUT* oneWire_Pinout) {
  uint8_t l_ui8_valRet;

  ONEWIRE_WRAP_PinLow(oneWire_Pinout->port, oneWire_Pinout->pin);
  ONEWIRE_WRAP_DelayUs(6);
  ONEWIRE_WRAP_PinRelease(oneWire_Pinout->port, oneWire_Pinout->pin);
  ONEWIRE_WRAP_DelayUs(9);

  l_ui8_valRet = (uint8_t)ONEWIRE_WRAP_PinRead(oneWire_Pinout->port, oneWire_Pinout->pin);
  ONEWIRE_WRAP_DelayUs(55);
  return l_ui8_valRet;
}

void ONEWIRE_WriteByte(ONEWIRE_PINOUT* oneWire_Pinout, uint8_t data) {
  for(uint8_t i = 0; i < 8; i++){
    if(data & (1U << i)) ONEWIRE_Write1(oneWire_Pinout);
    else ONEWIRE_Write0(oneWire_Pinout);
  }
}

uint8_t ONEWIRE_ReadByte(ONEWIRE_PINOUT* oneWire_Pinout) {
  uint8_t l_ui8_valRet = 0;
  for(uint8_t i = 0; i < 8; i++){
    if(ONEWIRE_ReadBit(oneWire_Pinout)) l_ui8_valRet |= (1U << i);
  }
  return l_ui8_valRet;
}

void ONEWIRE_DelayMs(uint32_t Time_ms) {
  ONEWIRE_WRAP_DelayMs(Time_ms);
}
