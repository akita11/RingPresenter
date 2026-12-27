// 電源・タッチ・画面はすべてM5Unifiedを使う
#include <M5Unified.h>

#include "config.h"
#include "power.h"
#include "round/panel.h"
#include "touch.h"

namespace {
M5Canvas canvas(&M5.Display);
}  // namespace

void powerBegin() {
  auto cfg = M5.config();
  cfg.internal_imu = false;
  cfg.internal_mic = false;
  cfg.internal_spk = false;
  M5.begin(cfg);
}

int batteryPercent() {
  const int percent = M5.Power.getBatteryLevel();
  return percent < 0 || percent > 100 ? -1 : percent;
}

bool touchBegin() { return M5.Display.touch() != nullptr; }

TouchPoint touchRead() {
  TouchPoint p;
  lgfx::touch_point_t t;
  if (M5.Display.getTouch(&t, 1) == 0) return p;
  p.down = true;
  p.x = constrain(static_cast<int>(t.x), 0, SCREEN_W - 1);
  p.y = constrain(static_cast<int>(t.y), 0, SCREEN_H - 1);
  if (TOUCH_FLIP_X) p.x = SCREEN_W - 1 - p.x;
  if (TOUCH_FLIP_Y) p.y = SCREEN_H - 1 - p.y;
  return p;
}

Canvas* panelBegin() {
  M5.Display.setRotation(ROTATE_180 ? 2 : 0);  // タッチ座標も一緒に回る
  canvas.setColorDepth(16);
  canvas.setPsram(true);
  return canvas.createSprite(SCREEN_W, SCREEN_H) != nullptr ? &canvas : nullptr;
}

void panelFlush() { canvas.pushSprite(0, 0); }

void panelBrightness(uint8_t level) { M5.Display.setBrightness(level); }
