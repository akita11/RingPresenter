// 画面表示とバックライト
#pragma once
#include <stdint.h>

bool uiBegin();
void uiShow(bool connected, int batteryPercent);
void uiFlash(bool right, uint32_t now);  // タップした側を短時間光らせる
void uiWake(uint32_t now);               // 操作があったのでバックライトを戻す
void uiTask(uint32_t now);
