/**
  ******************************************************************************
  * @file    main.c
  * @brief   月薪喵散味舞逐帧动画 - 主程序
  * @note    STM32L431RCT6, 80MHz HSE+PLL
  *          TFT: 1.8寸 128x160 软件SPI (ST7735S)
  *          引脚参考旧工程: PA0=CS, PC2=DC, PA5=RES, PA4=BL
  *                          PB8=SCLK, PB9=MOSI (软SPI)
  *          动画: 14帧循环, 每帧间隔120ms, 64x80 居中显示
  ******************************************************************************
  */
#include "main.h"
#include "gpio.h"
#include "tft18_spi.h"
#include "cat_anim.h"

/* ==================== 函数声明 ==================== */
static void SystemClock_Config(void);

/* ==================== 主函数 ==================== */
int main(void)
{
    uint8_t  frame_index = 0;
    uint32_t frame_count  = 0;

    /* ---- HAL 库初始化 ---- */
    HAL_Init();

    /* ---- 系统时钟配置: 80MHz ---- */
    SystemClock_Config();

    /* ---- GPIO 初始化 (软SPI引脚 + TFT控制引脚) ---- */
    MX_GPIO_Init();

    /* ---- TFT 屏初始化 (软SPI + ST7735S寄存器) ---- */
    TFT_Init();

    /* ---- 清屏 ---- */
    TFT_Clear(TFT_BLACK);
    HAL_Delay(500);

    /* ================================================================
       主循环: 无限循环播放月薪喵散味舞14帧动画
       图像 64x80 居中显示在 128x160 TFT 上
       每帧间隔: 120ms
       ================================================================ */
    while (1)
    {
        for (frame_index = 0; frame_index < ANIM_FRAME_COUNT; frame_index++)
        {
            /* 居中绘制当前帧 */
            TFT_ShowImage(FRAME_OFFSET_X, FRAME_OFFSET_Y,
                          FRAME_WIDTH, FRAME_HEIGHT,
                          cat_anim_frames[frame_index]);

            frame_count++;

            HAL_Delay(ANIM_FRAME_DELAY);
        }
    }
}

/* ==================== 系统时钟配置 ==================== */
/**
  * @brief  系统时钟: HSE(8MHz) + PLL -> 80MHz
  *         PLLM=1, PLLN=20, PLLR=2  =>  8*20/2=80MHz
  */
static void SystemClock_Config(void)
{
    RCC_OscInitTypeDef       RCC_OscInitStruct   = {0};
    RCC_ClkInitTypeDef       RCC_ClkInitStruct   = {0};
    RCC_PeriphCLKInitTypeDef PeriphClkInitStruct = {0};

    RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
    RCC_OscInitStruct.HSEState       = RCC_HSE_ON;
    RCC_OscInitStruct.PLL.PLLState   = RCC_PLL_ON;
    RCC_OscInitStruct.PLL.PLLSource  = RCC_PLLSOURCE_HSE;
    RCC_OscInitStruct.PLL.PLLM       = 1;
    RCC_OscInitStruct.PLL.PLLN       = 20;
    RCC_OscInitStruct.PLL.PLLP       = RCC_PLLP_DIV7;
    RCC_OscInitStruct.PLL.PLLQ       = RCC_PLLQ_DIV2;
    RCC_OscInitStruct.PLL.PLLR       = RCC_PLLR_DIV2;

    if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
        Error_Handler();

    RCC_ClkInitStruct.ClockType      = RCC_CLOCKTYPE_HCLK |
                                       RCC_CLOCKTYPE_SYSCLK |
                                       RCC_CLOCKTYPE_PCLK1 |
                                       RCC_CLOCKTYPE_PCLK2;
    RCC_ClkInitStruct.SYSCLKSource   = RCC_SYSCLKSOURCE_PLLCLK;
    RCC_ClkInitStruct.AHBCLKDivider  = RCC_SYSCLK_DIV1;
    RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
    RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

    if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_4) != HAL_OK)
        Error_Handler();

    PeriphClkInitStruct.PeriphClockSelection = RCC_PERIPHCLK_USART2;
    PeriphClkInitStruct.Usart2ClockSelection = RCC_USART2CLKSOURCE_PCLK1;
    HAL_RCCEx_PeriphCLKConfig(&PeriphClkInitStruct);

    HAL_SYSTICK_Config(HAL_RCC_GetHCLKFreq() / 1000U);
    HAL_SYSTICK_CLKSourceConfig(SYSTICK_CLKSOURCE_HCLK);
    HAL_NVIC_SetPriority(SysTick_IRQn, 0, 0);
}

/* ==================== 错误处理 ==================== */
void Error_Handler(void)
{
    __disable_irq();
    while (1) { }
}
