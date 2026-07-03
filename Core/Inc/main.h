/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.h
  * @brief          : Header for main.c file.
  *                   STM32L431RCT6 月薪喵散味舞动画项目
  * @note           引脚定义参考旧工程 SPI_LCD
  ******************************************************************************
  */
/* USER CODE END Header */

#ifndef __MAIN_H
#define __MAIN_H

#ifdef __cplusplus
extern "C" {
#endif

#include "stm32l4xx_hal.h"

void Error_Handler(void);

/* ==================== TFT 引脚 (参考旧工程 SPI_LCD) ==================== */
#define TFT_CS_Pin        GPIO_PIN_0
#define TFT_CS_GPIO_Port  GPIOA

#define TFT_DC_Pin        GPIO_PIN_2
#define TFT_DC_GPIO_Port  GPIOC

#define TFT_RES_Pin       GPIO_PIN_5
#define TFT_RES_GPIO_Port GPIOA

#define TFT_BL_Pin        GPIO_PIN_4
#define TFT_BL_GPIO_Port  GPIOA

/* 软件模拟 SPI (旧工程: PB8=SCLK, PB9=MOSI) */
#define TFT_SCLK_Pin      GPIO_PIN_8
#define TFT_SCLK_GPIO_Port GPIOB
#define TFT_MOSI_Pin      GPIO_PIN_9
#define TFT_MOSI_GPIO_Port GPIOB

/* 按键引脚 (可选 - PA0 已被 CS 占用，改用其他脚或不用) */
/* #define KEY_Pin        ... */

/* ==================== 屏幕 / 帧参数 ==================== */
#define SCREEN_WIDTH      128
#define SCREEN_HEIGHT     160

#define FRAME_WIDTH       64
#define FRAME_HEIGHT      80

#define FRAME_OFFSET_X    ((SCREEN_WIDTH  - FRAME_WIDTH)  / 2)  /* 32 */
#define FRAME_OFFSET_Y    ((SCREEN_HEIGHT - FRAME_HEIGHT) / 2)  /* 40 */

#define ANIM_FRAME_COUNT  14
#define ANIM_FRAME_DELAY  120

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
