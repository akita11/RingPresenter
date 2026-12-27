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
  // 一定周期で呼ぶ。downがfalseのときx, y, contactは無視される
  Gesture update(bool down, int x, int y, uint32_t now, uint8_t contact = 0);

 private:
  Gesture finish();  // 接触の終わり。タップならそれを返す
  void beginTouch(int x, int y, uint32_t now);
  void beginDrag(int x, int y, uint32_t now);
  Gesture dragRaw(int x, int y, uint32_t now);
  Gesture dragSmooth(int x, int y, uint32_t now);

  bool touching_ = false;
  bool dragging_ = false;
  bool hasDragged_ = false;
  uint8_t contact_ = 0;
  int startX_ = 0, startY_ = 0;
  int lastX_ = 0, lastY_ = 0;
  uint32_t startMs_ = 0;
  uint32_t lastDownMs_ = 0;   // 最後に接触を確認した時刻
  uint32_t lastMoveMs_ = 0;   // 最後に座標が変わった時刻（平滑化ありでは前回の更新時刻）
  uint32_t dragEndMs_ = 0;

  // 平滑化ありのときの状態
  float filtX_ = 0, filtY_ = 0;  // 平滑化した指の位置
  float velX_ = 0, velY_ = 0;    // 平滑化した指の速度 [px/ms]
  float outX_ = 0, outY_ = 0;    // カーソルに反映済みの指の位置
};
