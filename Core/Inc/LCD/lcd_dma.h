/*
 * lcd_dma.h
 *
 *  Created on: 3 Jun 2026
 *      Author: Hamid
 */

#ifndef INC_LCD_LCD_DMA_H_
#define INC_LCD_LCD_DMA_H_

#include "main.h"

static void DMA_RegisterCallBack(DMA_HandleTypeDef *hmda);
static void DMA_TransferComplete(DMA_HandleTypeDef *han);
static void DMA_TransferError(DMA_HandleTypeDef *han);
#endif /* INC_LCD_LCD_DMA_H_ */
