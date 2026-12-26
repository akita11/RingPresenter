// CST816T タッチコントローラ
#pragma once

struct TouchPoint {
  bool down = false;
  int x = 0;  // 画面座標（左上が原点）
  int y = 0;
};

bool touchBegin();  // Wire.begin()の後に呼ぶ
TouchPoint touchRead();
