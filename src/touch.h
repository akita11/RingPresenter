// タッチパネル（実装は機種ごとのフォルダ）
#pragma once

struct TouchPoint {
  bool down = false;
  int x = 0;  // 画面座標（左上が原点）
  int y = 0;
};

bool touchBegin();  // powerBegin()の後に呼ぶ
TouchPoint touchRead();
