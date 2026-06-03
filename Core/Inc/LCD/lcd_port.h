/*
 * lvgl_port.h
 *
 *  Created on: 3 Jun 2026
 *      Author: Hamid
 */

#ifndef INC_LCD_LCD_PORT_H_
#define INC_LCD_LCD_PORT_H_

#include "main.h"

#define TFT_HOR_RES 240
#define TFT_VER_RES 320

void lvgl_driver_init(DMA_HandleTypeDef *han);

#endif /* INC_LCD_LCD_PORT_H_ */
