/*
 * lcd_dma.c
 *
 *  Created on: 3 Jun 2026
 *      Author: Hamid
 */

#include"lcd_dma.h"

static void DMA_RegisterCallBack(DMA_HandleTypeDef *hmda)
{
  HAL_NVIC_DisableIRQ(DMA2_Stream0_IRQn);
  HAL_NVIC_ClearPendingIRQ(DMA2_Stream0_IRQn);
  /*##-5- Select Callbacks functions called after Transfer complete and Transfer error */
  HAL_DMA_RegisterCallback(hmda, HAL_DMA_XFER_CPLT_CB_ID, DMA_TransferComplete);
  HAL_DMA_RegisterCallback(hmda, HAL_DMA_XFER_ERROR_CB_ID, DMA_TransferError);

  /*##-6- Configure NVIC for DMA transfer complete/error interrupts ##########*/
  HAL_NVIC_SetPriority(DMA2_Stream0_IRQn, 0, 0);
  HAL_NVIC_EnableIRQ(DMA2_Stream0_IRQn);
}
static void DMA_TransferComplete(DMA_HandleTypeDef *han)
{
//	y_fill_act ++;
//
//	if(y_fill_act > y2_fill) {
//		  lv_disp_flush_ready(&disp_drv);
//	} else {
//	  buf_to_flush += x2_flush - x1_flush + 1;
//	  /*##-7- Start the DMA transfer using the interrupt mode ####################*/
//	  /* Configure the source, destination and buffer size DMA fields and Start DMA Stream transfer */
//	  /* Enable All the DMA interrupts */
//	  if(HAL_DMA_Start_IT(han,(uint32_t)buf_to_flush, (uint32_t)&my_fb[y_fill_act * TFT_HOR_RES + x1_flush],
//						  (x2_flush - x1_flush + 1)) != HAL_OK)
//	  {
//	    while(1);	/*Halt on error*/
//	  }
//	}
}

/**
  * @brief  DMA conversion error callback
  * @note   This function is executed when the transfer error interrupt
  *         is generated during DMA transfer
  * @retval None
  */
static void DMA_TransferError(DMA_HandleTypeDef *han)
{

}
