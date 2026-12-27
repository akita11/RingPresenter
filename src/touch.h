// タッチパネル（実装は機種ごとのフォルダ）
#pragma once
#include <stdint.h>

struct TouchPoint {
  bool down = false;
  int x = 0;  // 画面座標（左上が原点）
  int y = 0;
  uint8_t contact = 0;  // 離れたことを検出できないまま別の接触に替わったら値が変わる
};

bool touchBegin();  // powerBegin()の後に呼ぶ
TouchPoint touchRead();
