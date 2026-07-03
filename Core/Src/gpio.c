/**
  ******************************************************************************
  * @file    gpio.c
  * @brief   GPIO 初始化 - 月薪喵动画项目
  * @note    引脚参考旧工程 SPI_LCD:
  *          PA0=CS, PC2=DC, PA5=RES, PA4=BL
  *          PB8=SCLK(软SPI), PB9=MOSI(软SPI)
  ******************************************************************************
  */
#include "gpio.h"

void MX_GPIO_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStruct = {0};

    /* ---- 使能 GPIO 时钟 ---- */
    __HAL_RCC_GPIOA_CLK_ENABLE();
    __HAL_RCC_GPIOB_CLK_ENABLE();
    __HAL_RCC_GPIOC_CLK_ENABLE();

    /* ---- 初始化输出默认电平 ---- */
    /* CS=高(失能), DC=高, RES=高, BL=低, SCLK=高, MOSI=高 */
    HAL_GPIO_WritePin(GPIOA, TFT_CS_Pin | TFT_RES_Pin | TFT_BL_Pin, GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOC, TFT_DC_Pin, GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOB, TFT_SCLK_Pin | TFT_MOSI_Pin, GPIO_PIN_SET);

    /* ==================== TFT 控制引脚 (推挽输出) ==================== */
    /* PA0=CS, PA5=RES, PA4=BL */
    GPIO_InitStruct.Pin   = TFT_CS_Pin | TFT_RES_Pin | TFT_BL_Pin;
    GPIO_InitStruct.Mode  = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Pull  = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

    /* PC2=DC */
    GPIO_InitStruct.Pin   = TFT_DC_Pin;
    GPIO_InitStruct.Mode  = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Pull  = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
    HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);

    /* ==================== 软件 SPI 引脚 (推挽输出) ==================== */
    /* PB8=SCLK, PB9=MOSI */
    GPIO_InitStruct.Pin   = TFT_SCLK_Pin | TFT_MOSI_Pin;
    GPIO_InitStruct.Mode  = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Pull  = GPIO_PULLUP;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
    HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);
}
