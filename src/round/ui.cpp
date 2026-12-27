// 円形AMOLED機種の画面表示
#include "ui.h"

#include <Arduino.h>

#include "config.h"
#include "panel.h"

namespace {

constexpr uint16_t rgb(uint8_t r, uint8_t g, uint8_t b) {
  return ((r & 0xF8) << 8) | ((g & 0xFC) << 3) | (b >> 3);
}
constexpr int BAR_H = 112;  // 上端の状態表示
constexpr uint32_t FLASH_MS = 150;
constexpr uint16_t COL_BG = rgb(0, 0, 0);
constexpr uint16_t COL_LINE = rgb(60, 68, 84);
constexpr uint16_t COL_ARROW = rgb(120, 200, 255);
constexpr uint16_t COL_FLASH = rgb(40, 120, 200);
constexpr uint16_t COL_TEXT = rgb(230, 234, 240);
constexpr uint16_t COL_WARN = rgb(255, 170, 60);

Canvas* gfx = nullptr;
bool dirty = false;  // 転送に時間がかかるため、描画はuiTask()でまとめて行う
bool shownConnected = false;
int shownBattery = -1;
bool flashing = false;
bool flashRight = false;
uint32_t flashMs = 0;
uint32_t lastActiveMs = 0;
int brightness = -1;

void setBrightness(uint8_t level) {
  if (brightness == level) return;
  brightness = level;
  panelBrightness(level);
}

void centerText(const char* s, int y, uint8_t size, uint16_t color) {
  gfx->setTextSize(size);
  gfx->setTextColor(color);
  gfx->setCursor((SCREEN_W - static_cast<int>(strlen(s)) * 6 * size) / 2, y);
  gfx->print(s);
}

void drawHalf(bool right) {
  const int cx = SCREEN_W / 2 + (right ? 108 : -108), cy = 252;
  const int d = right ? 38 : -38;
  if (flashing && flashRight == right) {
    gfx->fillRect(right ? SCREEN_W / 2 + 1 : 0, BAR_H, SCREEN_W / 2, SCREEN_H - BAR_H, COL_FLASH);
  }
  gfx->fillTriangle(cx + d, cy, cx - d, cy - 64, cx - d, cy + 64, COL_ARROW);
}

void draw() {
  dirty = false;
  gfx->fillScreen(COL_BG);
  char bat[8] = "--%";
  if (shownBattery >= 0) snprintf(bat, sizeof(bat), "%d%%", shownBattery);
  centerText(bat, 36, 3, COL_TEXT);

  if (shownConnected) {
    centerText("Connected", 76, 2, COL_TEXT);
    drawHalf(false);
    drawHalf(true);
    gfx->drawFastHLine(0, BAR_H - 1, SCREEN_W, COL_LINE);
    gfx->drawFastVLine(SCREEN_W / 2, BAR_H, SCREEN_H - BAR_H, COL_LINE);
  } else {
    centerText("Bluetooth", 170, 6, COL_ARROW);
    centerText("waiting...", 240, 3, COL_WARN);
    centerText(DEVICE_NAME, 300, 3, COL_TEXT);
  }
  panelFlush();
}

}  // namespace

bool uiBegin() {
  gfx = panelBegin();
  if (gfx == nullptr) return false;
  draw();
  uiWake(millis());
  return true;
}

void uiShow(bool connected, int batteryPercent) {
  shownConnected = connected;
  shownBattery = batteryPercent;
  flashing = false;
  dirty = true;
}

void uiFlash(bool right, uint32_t now) {
  if (!shownConnected) return;
  flashing = true;
  flashRight = right;
  flashMs = now;
  dirty = true;
}

void uiWake(uint32_t now) {
  if (gfx == nullptr) return;
  lastActiveMs = now;
  setBrightness(BRIGHT_ON);
}

void uiTask(uint32_t now) {
  if (gfx == nullptr) return;
  if (flashing && now - flashMs >= FLASH_MS) {
    flashing = false;
    dirty = true;
  }
  if (dirty) draw();

  const uint32_t idle = now - lastActiveMs;
  if (idle >= OFF_AFTER_MS) {
    setBrightness(0);
  } else if (idle >= DIM_AFTER_MS) {
    setBrightness(BRIGHT_DIM);
  }
}
