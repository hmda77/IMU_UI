/*
 * lcd_io.h
 *
 *  Created on: 3 Jun 2026
 *      Author: Hamid
 */

#ifndef INC_LCD_LCD_IO_H_
#define INC_LCD_LCD_IO_H_

#include "main.h"

#define SPIx_TIMEOUT_MAX              ((uint32_t)0x1000)


#define LCD_CS_LOW()  HAL_GPIO_WritePin(CSX_GPIO_Port, CSX_Pin, GPIO_PIN_RESET)
#define LCD_CS_HIGH() HAL_GPIO_WritePin(CSX_GPIO_Port, CSX_Pin, GPIO_PIN_SET)

#define LCD_WR_LOW()  HAL_GPIO_WritePin(WRX_DCX_GPIO_Port, WRX_DCX_Pin, GPIO_PIN_RESET)
#define LCD_WR_HIGH() HAL_GPIO_WritePin(WRX_DCX_GPIO_Port, WRX_DCX_Pin, GPIO_PIN_SET)

#define LCD_RD_LOW()  HAL_GPIO_WritePin(RDX_GPIO_Port, RDX_Pin, GPIO_PIN_RESET)
#define LCD_RD_HIGH() HAL_GPIO_WritePin(RDX_GPIO_Port, RDX_Pin, GPIO_PIN_SET)


/* LCD IO functions */
void 	 LCD_IO_Init(SPI_HandleTypeDef *spi_handler);
void     LCD_IO_WriteData(uint16_t RegValue);
void     LCD_IO_WriteReg(uint8_t Reg);
uint32_t LCD_IO_ReadData(uint16_t RegValue, uint8_t ReadSize);
void     LCD_Delay (uint32_t delay);


#endif /* INC_LCD_LCD_IO_H_ */
