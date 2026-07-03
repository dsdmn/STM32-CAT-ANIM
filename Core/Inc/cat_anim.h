/**
  ******************************************************************************
  * @file    cat_anim.h
  * @brief   月薪喵散味舞 14帧逐帧动画 RGB565 图像数据接口
  * @note    图像尺寸: 64x80 像素, 居中显示在 128x160 TFT 上
  *          RGB565格式, 使用 PCtoLCD2002 取模
  *          取模参数: 行式扫描, RGB565高位在前, 16位C语言数组
  *
  *          每帧: 64*80=5120像素 = 10240字节 ≈ 10KB
  *          14帧总计: ~140KB
  ******************************************************************************
  */
#ifndef __CAT_ANIM_H__
#define __CAT_ANIM_H__

#include "main.h"

/* 单帧像素数 */
#define FRAME_PIXELS  (FRAME_WIDTH * FRAME_HEIGHT)  /* 64*80 = 5120 */

/* ============================================================
   14帧图像数组外部引用接口
   ============================================================ */
extern const uint16_t cat_frame1[FRAME_PIXELS];
extern const uint16_t cat_frame2[FRAME_PIXELS];
extern const uint16_t cat_frame3[FRAME_PIXELS];
extern const uint16_t cat_frame4[FRAME_PIXELS];
extern const uint16_t cat_frame5[FRAME_PIXELS];
extern const uint16_t cat_frame6[FRAME_PIXELS];
extern const uint16_t cat_frame7[FRAME_PIXELS];
extern const uint16_t cat_frame8[FRAME_PIXELS];
extern const uint16_t cat_frame9[FRAME_PIXELS];
extern const uint16_t cat_frame10[FRAME_PIXELS];
extern const uint16_t cat_frame11[FRAME_PIXELS];
extern const uint16_t cat_frame12[FRAME_PIXELS];
extern const uint16_t cat_frame13[FRAME_PIXELS];
extern const uint16_t cat_frame14[FRAME_PIXELS];

/* 动画帧指针数组 (供播放器遍历) */
extern const uint16_t *const cat_anim_frames[ANIM_FRAME_COUNT];

#endif /* __CAT_ANIM_H__ */
