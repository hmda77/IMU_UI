/*
 * lcd_dma.c
 *
 *  Created on: 3 Jun 2026
 *      Author: Hamid
 */

#include "lcd_dma.h"

void DMA_InitCallBack(DMA_HandleTypeDef *hmda)
{
  HAL_NVIC_DisableIRQ(DMA2_Stream0_IRQn);
  HAL_NVIC_ClearPendingIRQ(DMA2_Stream0_IRQn);
  /*##-5- Select Callbacks functions called after Transfer complete and Transfer error */
  HAL_DMA_RegisterCallback(hmda, HAL_DMA_XFER_CPLT_CB_ID, DMA_TransferCompleteCallback);
  HAL_DMA_RegisterCallback(hmda, HAL_DMA_XFER_ERROR_CB_ID, DMA_TransferErrorCallback);

  /*##-6- Configure NVIC for DMA transfer complete/error interrupts ##########*/
  HAL_NVIC_SetPriority(DMA2_Stream0_IRQn, 0, 0);
  HAL_NVIC_EnableIRQ(DMA2_Stream0_IRQn);
}
__weak void DMA_TransferCompleteCallback(DMA_HandleTypeDef *han)
{

}

/**
  * @brief  DMA conversion error callback
  * @note   This function is executed when the transfer error interrupt
  *         is generated during DMA transfer
  * @retval None
  */
__weak void DMA_TransferErrorCallback(DMA_HandleTypeDef *han)
{

}
