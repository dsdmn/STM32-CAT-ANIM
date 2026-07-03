# 月薪喵散味舞 STM32 动画播放器

基于 STM32L431RCT6 + 1.8寸 ST7735 SPI TFT（128×160），播放 14 帧月薪喵散味舞逐帧动画。

## 硬件

| 物料 | 规格 |
|------|------|
| 主控 | STM32L431RCT6（Cortex-M4, 256KB Flash） |
| 屏幕 | 1.8寸 ST7735 SPI TFT, 128×160 RGB565 |
| 供电 | 3.3V |

## 引脚接线（软件SPI）

| TFT | STM32 |
|-----|-------|
| CS  | PA0 |
| DC  | PC2 |
| RES | PA5 |
| BL  | PA4 |
| SCLK | PB8 |
| MOSI | PB9 |
| VCC | 3.3V |
| GND | GND |

## 编译

Keil MDK V5，ARMCC V5.06。

打开 `MDK-ARM\CAT_ANIM\CAT_ANIM.uvprojx` 编译下载。

## 动画参数

- 14 帧逐帧动画，64×80 RGB565
- 帧间隔 120ms
- 循环播放

## 目录结构

```
├── Core/
│   ├── Inc/          # 头文件
│   └── Src/          # 源文件
│       ├── main.c            # 主程序（80MHz时钟 + 动画循环）
│       ├── tft18_spi.c       # TFT驱动（软件SPI + ST7735S初始化）
│       ├── gpio.c            # GPIO初始化
│       ├── cat_anim_data.c   # 14帧图像数据（RGB565 C数组）
│       └── ...
├── Drivers/          # STM32 HAL库 + CMSIS
└── MDK-ARM/          # Keil工程 + 启动文件
```
