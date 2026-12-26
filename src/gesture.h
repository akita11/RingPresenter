// タッチ座標列を「カーソル移動」と「左右タップ」に振り分ける（ハードウェア非依存）
#pragma once
#include <stdint.h>

enum class GestureType { None, Move, TapLeft, TapRight };

struct Gesture {
  GestureType type = GestureType::None;
  float dx = 0;
  float dy = 0;
};

class GestureDetector {
 public:
  // 一定周期で呼ぶ。downがfalseのときx, yは無視される
  Gesture update(bool down, int x, int y, uint32_t now);

 private:
  bool touching_ = false;
  bool dragging_ = false;
  bool hasDragged_ = false;
  int startX_ = 0, startY_ = 0;
  int lastX_ = 0, lastY_ = 0;
  uint32_t startMs_ = 0;
  uint32_t lastDownMs_ = 0;   // 最後に接触を確認した時刻
  uint32_t lastMoveMs_ = 0;   // 最後に座標が変わった時刻
  uint32_t dragEndMs_ = 0;
};
