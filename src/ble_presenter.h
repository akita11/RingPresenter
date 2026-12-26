// BLE HID（マウス＋キーボード複合デバイス）
#pragma once
#include <stdint.h>

void bleBegin(const char* name);
bool bleReady();                  // 接続・暗号化が済み、ホストが入力を受け付けている
void bleMove(float dx, float dy);  // カーソル移動量を加算
void bleTapKey(uint8_t usage);     // キーを1回押して離す
void bleSetBattery(uint8_t percent);
void bleTask(uint32_t now);        // loop()から毎回呼ぶ
