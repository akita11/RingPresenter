// 円形AMOLED機種の描画先。画面全体を一度メモリに描いてからまとめて転送する
// （CO5300は奇数座標から始まる部分転送を正しく表示できないため）
#pragma once
#include <stdint.h>

#ifdef BOARD_M5_STOPWATCH
#include <M5Unified.h>
using Canvas = M5Canvas;
#else
#include <Arduino_GFX_Library.h>
using Canvas = Arduino_Canvas;
#endif

Canvas* panelBegin();  // 失敗したらnullptr
void panelFlush();
void panelBrightness(uint8_t level);  // 0-255
