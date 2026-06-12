/*
 * sram.c
 *
 *  Created on: 3 Jun 2026
 *      Author: Hamid
 */

#include "sram.h"

volatile uint16_t * test_buffer = (volatile uint16_t *)SDRAM_BANK_ADDR;

void SDRAM_InitSequence(SDRAM_HandleTypeDef* hsdram)
{
    FMC_SDRAM_CommandTypeDef Command;
    __IO uint32_t tmpmrd =0;

    Command.CommandMode = FMC_SDRAM_CMD_CLK_ENABLE;
    Command.CommandTarget = FMC_SDRAM_CMD_TARGET_BANK2;
    Command.AutoRefreshNumber = 1;
    Command.ModeRegisterDefinition = 0;

    if (HAL_SDRAM_SendCommand(hsdram, &Command, 0xFFFF) != HAL_OK) {
        Error_Handler();
    }
    HAL_Delay(100);

    Command.CommandMode = FMC_SDRAM_CMD_PALL;
    Command.CommandTarget = FMC_SDRAM_CMD_TARGET_BANK2;
    Command.AutoRefreshNumber = 1;
    Command.ModeRegisterDefinition = 0;

    if (HAL_SDRAM_SendCommand(hsdram, &Command, 0xFFFF) != HAL_OK) {
        Error_Handler();
    }

    Command.CommandMode = FMC_SDRAM_CMD_AUTOREFRESH_MODE;
    Command.CommandTarget = FMC_SDRAM_CMD_TARGET_BANK2;
    Command.AutoRefreshNumber 	 = 4;
    Command.ModeRegisterDefinition = 0;

    if (HAL_SDRAM_SendCommand(hsdram, &Command, 0xFFFF) != HAL_OK) {
        Error_Handler();
    }

    tmpmrd = (uint32_t)SDRAM_MODEREG_BURST_LENGTH_2          |
                       SDRAM_MODEREG_BURST_TYPE_SEQUENTIAL   |
                       SDRAM_MODEREG_CAS_LATENCY_3           |
                       SDRAM_MODEREG_OPERATING_MODE_STANDARD |
                       SDRAM_MODEREG_WRITEBURST_MODE_SINGLE;

    Command.CommandMode = FMC_SDRAM_CMD_LOAD_MODE;
    Command.CommandTarget 		 = FMC_SDRAM_CMD_TARGET_BANK2;
    Command.AutoRefreshNumber 	 = 1;
    Command.ModeRegisterDefinition = tmpmrd;

    if (HAL_SDRAM_SendCommand(hsdram, &Command, 0xFFFF) != HAL_OK) {
        Error_Handler();
    }

    if (HAL_SDRAM_ProgramRefreshRate(hsdram, REFRESH_COUNT) != HAL_OK) {
        Error_Handler();
    }

    HAL_Delay(10);
}


void Test_SDRAM(void)
{
    /* 1. نوشتن الگو در SDRAM */
    for(uint32_t i = 0; i < 240 * 320; i++) {
        test_buffer[i] = 0x0000;  /* قرمز */
    }

    /* 2. خواندن و بررسی */
    uint32_t errors = 0;
    for(uint32_t i = 0; i < 240 * 320; i++) {
        if(test_buffer[i] != 0x0000) {
            errors++;
        }
    }

    if(errors == 0) {
        /* SDRAM سالم است */
        HAL_GPIO_WritePin(LD3_GPIO_Port, LD3_Pin, GPIO_PIN_SET);
    } else {
        /* SDRAM مشکل دارد */
        HAL_GPIO_WritePin(LD4_GPIO_Port, LD4_Pin, GPIO_PIN_SET);
    }
    HAL_Delay(1000);
}
