#include "sx1272.h"

/*------------------Déclaration des fonctions------------------*/

void SX1272_WriteReg(uint8_t regAddr, uint8_t regData) {
    SX1272_WRAP_Select();
    SX1272_WRAP_Transfer(regAddr | SX1272_WRITE_BIT);
    SX1272_WRAP_Transfer(regData);
    SX1272_WRAP_Deselect();
}

uint8_t SX1272_ReadReg(uint8_t regAddr) {
    SX1272_WRAP_Select();
    SX1272_WRAP_Transfer(regAddr & SX1272_ADDR_MASK);
    uint8_t l_ui8_retData = SX1272_WRAP_Transfer(0x00);    /* octet factice pour générer l'horloge */
    SX1272_WRAP_Deselect();
    return l_ui8_retData;
}
