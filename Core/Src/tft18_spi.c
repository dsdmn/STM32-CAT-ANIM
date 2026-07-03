/**
  ******************************************************************************
  * @file    tft18_spi.c
  * @brief   1.8寸 128x160 TFT 驱动 (软件模拟SPI, ST7735S)
  * @note    引脚参考旧工程 SPI_LCD:
  *          PA0=CS, PC2=DC, PA5=RES, PA4=BL, PB8=SCLK, PB9=MOSI
  ******************************************************************************
  */
#include "tft18_spi.h"

/* ==================== 引脚位操作宏 ==================== */
#define TFT_CS_LOW()    HAL_GPIO_WritePin(TFT_CS_GPIO_Port, TFT_CS_Pin, GPIO_PIN_RESET)
#define TFT_CS_HIGH()   HAL_GPIO_WritePin(TFT_CS_GPIO_Port, TFT_CS_Pin, GPIO_PIN_SET)

#define TFT_DC_LOW()    HAL_GPIO_WritePin(TFT_DC_GPIO_Port, TFT_DC_Pin, GPIO_PIN_RESET)
#define TFT_DC_HIGH()   HAL_GPIO_WritePin(TFT_DC_GPIO_Port, TFT_DC_Pin, GPIO_PIN_SET)

#define TFT_RES_LOW()   HAL_GPIO_WritePin(TFT_RES_GPIO_Port, TFT_RES_Pin, GPIO_PIN_RESET)
#define TFT_RES_HIGH()  HAL_GPIO_WritePin(TFT_RES_GPIO_Port, TFT_RES_Pin, GPIO_PIN_SET)

#define TFT_BL_LOW()    HAL_GPIO_WritePin(TFT_BL_GPIO_Port, TFT_BL_Pin, GPIO_PIN_RESET)
#define TFT_BL_HIGH()   HAL_GPIO_WritePin(TFT_BL_GPIO_Port, TFT_BL_Pin, GPIO_PIN_SET)

#define TFT_SCLK_LOW()  HAL_GPIO_WritePin(TFT_SCLK_GPIO_Port, TFT_SCLK_Pin, GPIO_PIN_RESET)
#define TFT_SCLK_HIGH() HAL_GPIO_WritePin(TFT_SCLK_GPIO_Port, TFT_SCLK_Pin, GPIO_PIN_SET)

#define TFT_MOSI_LOW()  HAL_GPIO_WritePin(TFT_MOSI_GPIO_Port, TFT_MOSI_Pin, GPIO_PIN_RESET)
#define TFT_MOSI_HIGH() HAL_GPIO_WritePin(TFT_MOSI_GPIO_Port, TFT_MOSI_Pin, GPIO_PIN_SET)

/* ==================== 软件SPI 写一字节 ==================== */
static void TFT_SPI_WriteByte(uint8_t dat)
{
    uint8_t i;
    TFT_CS_LOW();
    for (i = 0; i < 8; i++)
    {
        TFT_SCLK_LOW();
        if (dat & 0x80)
            TFT_MOSI_HIGH();
        else
            TFT_MOSI_LOW();
        TFT_SCLK_HIGH();
        dat <<= 1;
    }
    TFT_CS_HIGH();
}

/* ==================== 内部辅助 ==================== */
static void TFT_WriteCmd(uint8_t cmd)
{
    TFT_DC_LOW();
    TFT_SPI_WriteByte(cmd);
    TFT_DC_HIGH();
}

static void TFT_WriteData8(uint8_t dat)
{
    TFT_SPI_WriteByte(dat);
}

static void TFT_WriteData16(uint16_t dat)
{
    TFT_SPI_WriteByte((uint8_t)(dat >> 8));
    TFT_SPI_WriteByte((uint8_t)(dat & 0xFF));
}

static void TFT_SetWindow(uint16_t x1, uint16_t y1, uint16_t x2, uint16_t y2)
{
    TFT_WriteCmd(0x2A);
    TFT_WriteData16(x1 + 2);
    TFT_WriteData16(x2 + 2);

    TFT_WriteCmd(0x2B);
    TFT_WriteData16(y1 + 1);
    TFT_WriteData16(y2 + 1);

    TFT_WriteCmd(0x2C);
}

/* ==================== 公开接口 ==================== */

void TFT_Init(void)
{
    /* 硬件复位 */
    TFT_RES_LOW();
    HAL_Delay(100);
    TFT_RES_HIGH();
    HAL_Delay(100);

    /* 背光开 */
    TFT_BL_HIGH();
    HAL_Delay(100);

    /* ---- ST7735S 初始化序列 ---- */
    TFT_WriteCmd(0x11);  /* Sleep out */
    HAL_Delay(120);

    TFT_WriteCmd(0xB1);
    TFT_WriteData8(0x05); TFT_WriteData8(0x3C); TFT_WriteData8(0x3C);
    TFT_WriteCmd(0xB2);
    TFT_WriteData8(0x05); TFT_WriteData8(0x3C); TFT_WriteData8(0x3C);
    TFT_WriteCmd(0xB3);
    TFT_WriteData8(0x05); TFT_WriteData8(0x3C); TFT_WriteData8(0x3C);
    TFT_WriteData8(0x05); TFT_WriteData8(0x3C); TFT_WriteData8(0x3C);

    TFT_WriteCmd(0xB4);
    TFT_WriteData8(0x03);

    TFT_WriteCmd(0xC0);
    TFT_WriteData8(0x28); TFT_WriteData8(0x08); TFT_WriteData8(0x04);
    TFT_WriteCmd(0xC1);
    TFT_WriteData8(0xC0);
    TFT_WriteCmd(0xC2);
    TFT_WriteData8(0x0D); TFT_WriteData8(0x00);
    TFT_WriteCmd(0xC3);
    TFT_WriteData8(0x8D); TFT_WriteData8(0x2A);
    TFT_WriteCmd(0xC4);
    TFT_WriteData8(0x8D); TFT_WriteData8(0xEE);

    TFT_WriteCmd(0xC5);
    TFT_WriteData8(0x1A);

    TFT_WriteCmd(0x36);
    TFT_WriteData8(0xC0);

    /* Gamma */
    TFT_WriteCmd(0xE0);
    TFT_WriteData8(0x04); TFT_WriteData8(0x22); TFT_WriteData8(0x07);
    TFT_WriteData8(0x0A); TFT_WriteData8(0x2E); TFT_WriteData8(0x30);
    TFT_WriteData8(0x25); TFT_WriteData8(0x2A); TFT_WriteData8(0x28);
    TFT_WriteData8(0x26); TFT_WriteData8(0x2E); TFT_WriteData8(0x3A);
    TFT_WriteData8(0x00); TFT_WriteData8(0x01); TFT_WriteData8(0x03);
    TFT_WriteData8(0x13);

    TFT_WriteCmd(0xE1);
    TFT_WriteData8(0x04); TFT_WriteData8(0x16); TFT_WriteData8(0x06);
    TFT_WriteData8(0x0D); TFT_WriteData8(0x2D); TFT_WriteData8(0x26);
    TFT_WriteData8(0x23); TFT_WriteData8(0x27); TFT_WriteData8(0x27);
    TFT_WriteData8(0x25); TFT_WriteData8(0x2D); TFT_WriteData8(0x3B);
    TFT_WriteData8(0x00); TFT_WriteData8(0x01); TFT_WriteData8(0x04);
    TFT_WriteData8(0x13);

    TFT_WriteCmd(0x3A);
    TFT_WriteData8(0x05);

    TFT_WriteCmd(0x29);  /* Display on */
}

void TFT_Clear(uint16_t color)
{
    uint16_t i, j;

    TFT_SetWindow(0, 0, SCREEN_WIDTH - 1, SCREEN_HEIGHT - 1);

    TFT_DC_HIGH();
    for (i = 0; i < SCREEN_HEIGHT; i++)
    {
        for (j = 0; j < SCREEN_WIDTH; j++)
        {
            TFT_WriteData16(color);
        }
    }
}

void TFT_ShowImage(uint16_t x, uint16_t y, uint16_t w, uint16_t h, const uint16_t *img)
{
    uint32_t i;
    uint32_t pixel_count = (uint32_t)w * h;

    if (img == NULL) return;

    if ((x + w) > SCREEN_WIDTH)  w = SCREEN_WIDTH  - x;
    if ((y + h) > SCREEN_HEIGHT) h = SCREEN_HEIGHT - y;

    TFT_SetWindow(x, y, x + w - 1, y + h - 1);

    TFT_DC_HIGH();
    for (i = 0; i < pixel_count; i++)
    {
        TFT_WriteData16(img[i]);
    }
}

void TFT_BackLight(uint8_t state)
{
    if (state)
        TFT_BL_HIGH();
    else
        TFT_BL_LOW();
}

void TFT_Fill(uint16_t x1, uint16_t y1, uint16_t x2, uint16_t y2, uint16_t color)
{
    uint32_t pixel_count = (uint32_t)(x2 - x1 + 1) * (y2 - y1 + 1);
    uint32_t i;

    TFT_SetWindow(x1, y1, x2, y2);

    TFT_DC_HIGH();
    for (i = 0; i < pixel_count; i++)
    {
        TFT_WriteData16(color);
    }
}
