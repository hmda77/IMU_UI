/*
 * lcd_io.c
 *
 *  Created on: 3 Jun 2026
 *      Author: Hamid
 */


#include "lcd_io.h"

static SPI_HandleTypeDef *hspi;
static uint32_t SPIx_Read(uint8_t ReadSize);
static void SPIx_Write(uint16_t Value);

uint32_t SpixTimeout = SPIx_TIMEOUT_MAX; /*<! Value of Timeout when SPI communication fails */


/*****************	SPI Extension *****************/
static uint32_t SPIx_Read(uint8_t ReadSize)
{
  HAL_StatusTypeDef status = HAL_OK;
  uint32_t readvalue;

  status = HAL_SPI_Receive(hspi, (uint8_t*) &readvalue, ReadSize, SpixTimeout);

  /* Check the communication status */
  if(status != HAL_OK)
  {
    /* Re-Initialize the BUS */
//    SPIx_Error();
  }

  return readvalue;
}

static void SPIx_Write(uint16_t Value)
{
  HAL_StatusTypeDef status = HAL_OK;
  status = HAL_SPI_Transmit(hspi, (uint8_t*) &Value, 1, SpixTimeout);

  /* Check the communication status */
  if(status != HAL_OK)
  {
    /* Re-Initialize the BUS */
//    SPIx_Error();
  }
}


void LCD_IO_WriteReg(uint8_t Reg)
{
    LCD_WR_LOW();      /* Command Mode */
    LCD_CS_LOW();
    SPIx_Write(Reg);
    LCD_WR_HIGH();
    LCD_CS_HIGH();
}

void LCD_IO_Init(SPI_HandleTypeDef *spi_handler)
{
    /* Set or Reset the control line */
    LCD_CS_LOW();
    LCD_CS_HIGH();

    hspi = spi_handler;
}

/* ===== تابع نوشتن داده ===== */
void LCD_IO_WriteData(uint16_t RegValue)
{
    LCD_WR_HIGH();     /* Data Mode */
    LCD_CS_LOW();
    SPIx_Write(RegValue);
    LCD_CS_HIGH();
}

uint32_t LCD_IO_ReadData(uint16_t RegValue, uint8_t ReadSize)
{
  uint32_t readvalue = 0;

  LCD_CS_LOW();
  LCD_WR_LOW();
  SPIx_Write(RegValue);
  readvalue = SPIx_Read(ReadSize);

  LCD_WR_HIGH();
  LCD_CS_HIGH();

  return readvalue;
}

void LCD_Delay(uint32_t Delay)
{
  HAL_Delay(Delay);
}
