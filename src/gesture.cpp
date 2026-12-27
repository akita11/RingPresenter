#include "gesture.h"

#include <math.h>

#include "config.h"

namespace {

float cursorGain(float speed) {
  return fminf(CURSOR_GAIN + CURSOR_ACCEL * speed, CURSOR_GAIN_MAX);
}

// 1次ローパスフィルタの係数
float lowpass(float hz, float dtMs) {
  const float w = 2.0f * 3.14159265f * hz * dtMs / 1000.0f;
  return w / (w + 1.0f);
}

}  // namespace

Gesture GestureDetector::update(bool down, int x, int y, uint32_t now, uint8_t contact) {
  if (!down) {
    if (!touching_ || now - lastDownMs_ < RELEASE_DEBOUNCE_MS) return {};
    return finish();
  }

  if (touching_ && contact != contact_) {
    // 前の接触の終わりを処理し、位置の差をカーソル移動にせず新しい接触として始める
    const Gesture g = finish();
    contact_ = contact;
    beginTouch(x, y, now);
    return g;
  }
  contact_ = contact;
  if (!touching_) {
    beginTouch(x, y, now);
    return {};
  }
  lastDownMs_ = now;

  if (!dragging_) {
    const int sx = x - startX_, sy = y - startY_;
    // 判定に使った分は捨て、カーソルが跳ばないようにここから移動を始める
    if (sx * sx + sy * sy >= TAP_SLOP_PX * TAP_SLOP_PX) beginDrag(x, y, now);
    return {};
  }
  return CURSOR_SMOOTH_HZ > 0 ? dragSmooth(x, y, now) : dragRaw(x, y, now);
}

Gesture GestureDetector::finish() {
  Gesture g;
  touching_ = false;
  if (dragging_) {
    hasDragged_ = true;
    dragEndMs_ = lastDownMs_;
  } else if (lastDownMs_ - startMs_ <= TAP_MAX_MS) {
    g.type = startX_ < SCREEN_W / 2 ? GestureType::TapLeft : GestureType::TapRight;
  }
  return g;
}

void GestureDetector::beginTouch(int x, int y, uint32_t now) {
  touching_ = true;
  startX_ = x;
  startY_ = y;
  startMs_ = lastDownMs_ = now;
  beginDrag(x, y, now);
  // なぞっている途中で接触が切れた場合は、移動の続きとして扱う
  dragging_ = hasDragged_ && now - dragEndMs_ < DRAG_TAIL_MS;
}

void GestureDetector::beginDrag(int x, int y, uint32_t now) {
  dragging_ = true;
  lastX_ = x;
  lastY_ = y;
  lastMoveMs_ = now;
  filtX_ = outX_ = x;
  filtY_ = outY_ = y;
  velX_ = velY_ = 0;
}

Gesture GestureDetector::dragRaw(int x, int y, uint32_t now) {
  Gesture g;
  const int dx = x - lastX_, dy = y - lastY_;
  if (dx == 0 && dy == 0) return g;

  uint32_t dt = now - lastMoveMs_;
  if (dt < 5) dt = 5;
  const float gain = cursorGain(sqrtf(static_cast<float>(dx * dx + dy * dy)) / dt);
  g.type = GestureType::Move;
  g.dx = dx * gain;
  g.dy = dy * gain;
  lastX_ = x;
  lastY_ = y;
  lastMoveMs_ = now;
  return g;
}

// 座標のノイズが加速で増幅されないよう、位置と速度を平滑化してから倍率をかける。
// 遅い動きは強く、速い動きは弱く平滑化し、ふらつき防止と追従性を両立させる
Gesture GestureDetector::dragSmooth(int x, int y, uint32_t now) {
  Gesture g;
  float dt = now - lastMoveMs_;
  if (dt < 1) return g;
  if (dt > 50) dt = 50;
  lastMoveMs_ = now;

  const float kv = lowpass(CURSOR_SPEED_HZ, dt);
  velX_ += kv * ((x - lastX_) / dt - velX_);
  velY_ += kv * ((y - lastY_) / dt - velY_);
  lastX_ = x;
  lastY_ = y;
  const float speed = sqrtf(velX_ * velX_ + velY_ * velY_);

  const float kp = lowpass(CURSOR_SMOOTH_HZ + CURSOR_SMOOTH_BETA * speed, dt);
  filtX_ += kp * (x - filtX_);
  filtY_ += kp * (y - filtY_);

  // CURSOR_DEADBAND_PX以内の揺れは無視し、超えた分だけ動かす
  const float ex = filtX_ - outX_, ey = filtY_ - outY_;
  const float dist = sqrtf(ex * ex + ey * ey);
  if (dist <= CURSOR_DEADBAND_PX) return g;
  const float k = 1.0f - CURSOR_DEADBAND_PX / dist;
  outX_ += ex * k;
  outY_ += ey * k;
  const float gain = cursorGain(speed);
  g.type = GestureType::Move;
  g.dx = ex * k * gain;
  g.dy = ey * k * gain;
  return g;
}
