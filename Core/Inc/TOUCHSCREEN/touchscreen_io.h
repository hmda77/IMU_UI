/*
 * touchpad_io.h
 *
 *  Created on: 3 Jun 2026
 *      Author: Hamid
 */

#ifndef INC_TOUCHSCREEN_TOUCHSCREEN_IO_H_
#define INC_TOUCHSCREEN_TOUCHSCREEN_IO_H_

#include "main.h"

#define I2Cx_TIMEOUT_MAX                    0x3000 /*<! The value of the maximal timeout for I2C waiting loops */


void	 IOE_Init(I2C_HandleTypeDef *hi2c_set);
void     IOE_ITConfig (void);
void     IOE_Delay(uint32_t delay);
void     IOE_Write(uint8_t addr, uint8_t reg, uint8_t value);
uint8_t  IOE_Read(uint8_t addr, uint8_t reg);
uint16_t IOE_ReadMultiple(uint8_t addr, uint8_t reg, uint8_t *buffer, uint16_t length);


#endif /* INC_TOUCHSCREEN_TOUCHSCREEN_IO_H_ */
