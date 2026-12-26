#include "gesture.h"

#include <math.h>

#include "config.h"

Gesture GestureDetector::update(bool down, int x, int y, uint32_t now) {
  Gesture g;

  if (!down) {
    if (!touching_ || now - lastDownMs_ < RELEASE_DEBOUNCE_MS) return g;
    touching_ = false;
    if (dragging_) {
      hasDragged_ = true;
      dragEndMs_ = lastDownMs_;
    } else if (lastDownMs_ - startMs_ <= TAP_MAX_MS) {
      g.type = startX_ < SCREEN_W / 2 ? GestureType::TapLeft : GestureType::TapRight;
    }
    return g;
  }

  if (!touching_) {
    touching_ = true;
    // なぞっている途中で接触が切れた場合は、移動の続きとして扱う
    dragging_ = hasDragged_ && now - dragEndMs_ < DRAG_TAIL_MS;
    startX_ = lastX_ = x;
    startY_ = lastY_ = y;
    startMs_ = lastDownMs_ = lastMoveMs_ = now;
    return g;
  }
  lastDownMs_ = now;

  if (!dragging_) {
    const int sx = x - startX_, sy = y - startY_;
    if (sx * sx + sy * sy < TAP_SLOP_PX * TAP_SLOP_PX) return g;
    // 判定に使った分は捨て、カーソルが跳ばないようにここから移動を始める
    dragging_ = true;
    lastX_ = x;
    lastY_ = y;
    lastMoveMs_ = now;
    return g;
  }

  const int dx = x - lastX_, dy = y - lastY_;
  if (dx == 0 && dy == 0) return g;

  uint32_t dt = now - lastMoveMs_;
  if (dt < 5) dt = 5;
  const float speed = sqrtf(static_cast<float>(dx * dx + dy * dy)) / dt;
  const float gain = fminf(CURSOR_GAIN + CURSOR_ACCEL * speed, CURSOR_GAIN_MAX);
  g.type = GestureType::Move;
  g.dx = dx * gain;
  g.dy = dy * gain;
  lastX_ = x;
  lastY_ = y;
  lastMoveMs_ = now;
  return g;
}
