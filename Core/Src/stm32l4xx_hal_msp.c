/**
  ******************************************************************************
  * @file    stm32l4xx_hal_msp.c
  * @brief   HAL MSP 初始化
  * @note    软SPI无需外设时钟, 仅需系统MSP
  ******************************************************************************
  */
#include "main.h"

void HAL_MspInit(void)
{
    __HAL_RCC_SYSCFG_CLK_ENABLE();
    __HAL_RCC_PWR_CLK_ENABLE();
}
