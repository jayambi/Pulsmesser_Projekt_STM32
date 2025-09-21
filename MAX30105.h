/*
 * MAX30105.h
 *
 *  Created on: Apr 28, 2020
 *      Author: catreggionpo
 */

#ifndef INC_MAX30105_H_
#define INC_MAX30105_H_

/********************************************************************************************/
/* Constants                                                                               */
/********************************************************************************************/

// Address of the particle sensor
extern const uint8_t MAX30105_ADDR;
// Addresses of the particle sensor registers
extern const uint8_t REG_FIFO_Config;
extern const uint8_t REG_Mode;
extern const uint8_t REG_Part_Sens;
extern const uint8_t REG_LED_Pulse_Red;
extern const uint8_t REG_LED_Pulse_IR;
extern const uint8_t REG_LED_Pulse_Green;
extern const uint8_t REG_LED_Pulse_Pilot;
extern const uint8_t REG_Slot_12;
extern const uint8_t REG_Slot_34;
extern const uint8_t REG_FIFO_WR_PTR;
extern const uint8_t REG_FIFO_OVF_CNT;
extern const uint8_t REG_FIFO_RD_PTR;
extern const uint8_t REG_FIFO;

/********************************************************************************************/
 /* Functions                                                                               */
/********************************************************************************************/

void MAX30105_Init(void);
uint32_t MAX30105_Read_Data(uint8_t wavelenght);

#endif /* INC_MAX30105_H_ */
