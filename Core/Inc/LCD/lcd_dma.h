/*
 * lcd_dma.h
 *
 *  Created on: 3 Jun 2026
 *      Author: Hamid
 */

#ifndef INC_LCD_LCD_DMA_H_
#define INC_LCD_LCD_DMA_H_

#include "main.h"

void DMA_InitCallBack(DMA_HandleTypeDef *hmda);
__weak void DMA_TransferCompleteCallback(DMA_HandleTypeDef *han);
__weak void DMA_TransferErrorCallback(DMA_HandleTypeDef *han);

#endif /* INC_LCD_LCD_DMA_H_ */
