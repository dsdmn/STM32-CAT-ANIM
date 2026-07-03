/**
  ******************************************************************************
  * @file    tft18_spi.h
  * @brief   1.8寸 128x160 SPI TFT RGB565 驱动头文件
  * @note    基于硬件 SPI1，兼容 ST7735S 控制器
  ******************************************************************************
  */
#ifndef __TFT18_SPI_H__
#define __TFT18_SPI_H__

#include "main.h"

/* ==================== 基础TFT驱动接口 ==================== */

/**
  * @brief  屏幕初始化 (硬件SPI1 + ST7735S寄存器配置)
  */
void TFT_Init(void);

/**
  * @brief  全屏清屏
  * @param  color: RGB565 颜色值
  */
void TFT_Clear(uint16_t color);

/**
  * @brief  在指定坐标绘制图片
  * @param  x:   左上角 X 坐标 (0~127)
  * @param  y:   左上角 Y 坐标 (0~159)
  * @param  w:   图片宽度
  * @param  h:   图片高度
  * @param  img: RGB565 图像数据数组指针
  */
void TFT_ShowImage(uint16_t x, uint16_t y, uint16_t w, uint16_t h, const uint16_t *img);

/* ==================== 辅助接口 ==================== */

/**
  * @brief  设置背光亮度
  * @param  state: 1=亮, 0=灭
  */
void TFT_BackLight(uint8_t state);

/**
  * @brief  填充矩形区域
  * @param  x1,y1: 起点
  * @param  x2,y2: 终点
  * @param  color: RGB565 颜色
  */
void TFT_Fill(uint16_t x1, uint16_t y1, uint16_t x2, uint16_t y2, uint16_t color);

/* ==================== 常用颜色宏 ==================== */
#define TFT_WHITE       0xFFFF
#define TFT_BLACK       0x0000
#define TFT_RED         0xF800
#define TFT_GREEN       0x07E0
#define TFT_BLUE        0x001F
#define TFT_YELLOW      0xFFE0
#define TFT_CYAN        0x07FF
#define TFT_MAGENTA     0xF81F
#define TFT_GRAY        0x8430

#endif /* __TFT18_SPI_H__ */
