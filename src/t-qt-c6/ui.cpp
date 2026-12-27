#include "ui.h"

#include <Arduino.h>
#include <Arduino_GFX_Library.h>

#include "config.h"

namespace {

constexpr int BAR_H = 18;  // 上端の状態表示
constexpr uint32_t FLASH_MS = 150;
constexpr uint16_t COL_BG = RGB565(16, 20, 28);
constexpr uint16_t COL_LINE = RGB565(60, 68, 84);
constexpr uint16_t COL_ARROW = RGB565(120, 200, 255);
constexpr uint16_t COL_FLASH = RGB565(40, 120, 200);
constexpr uint16_t COL_TEXT = RGB565(230, 234, 240);
constexpr uint16_t COL_WARN = RGB565(255, 170, 60);

Arduino_DataBus* bus = new Arduino_HWSPI(PIN_LCD_DC, PIN_LCD_CS, PIN_LCD_SCLK, PIN_LCD_MOSI);
#ifdef LCD_DRIVER_ST7735
Arduino_GFX* gfx = new Arduino_ST7735(bus, PIN_LCD_RST, ROTATE_180 ? 2 : 0, true,
                                      SCREEN_W, SCREEN_H, 2, 3, 2, 3);
#else
Arduino_GFX* gfx = new Arduino_GC9107(bus, PIN_LCD_RST, ROTATE_180 ? 2 : 0, true,
                                      SCREEN_W, SCREEN_H, 2, 1, 0, 0);
#endif

bool shownConnected = false;
bool flashing = false;
bool flashRight = false;
uint32_t flashMs = 0;
uint32_t lastActiveMs = 0;
int backlight = -1;

void setBacklight(uint8_t level) {
  if (backlight == level) return;
  backlight = level;
  ledcWrite(PIN_LCD_BL, 255 - level);  // LOWで点灯
}

void centerText(const char* s, int y, uint8_t size, uint16_t color) {
  gfx->setTextSize(size);
  gfx->setTextColor(color);
  gfx->setCursor((SCREEN_W - static_cast<int>(strlen(s)) * 6 * size) / 2, y);
  gfx->print(s);
}

void drawHalf(bool right, uint16_t bg) {
  const int x0 = right ? SCREEN_W / 2 + 1 : 0;
  const int w = SCREEN_W / 2 - 1;
  const int cx = x0 + w / 2, cy = BAR_H + (SCREEN_H - BAR_H) / 2;
  const int d = right ? 12 : -12;
  gfx->fillRect(x0, BAR_H, w, SCREEN_H - BAR_H, bg);
  gfx->fillTriangle(cx + d, cy, cx - d, cy - 20, cx - d, cy + 20, COL_ARROW);
}

}  // namespace

bool uiBegin() {
  pinMode(PIN_LCD_BL, OUTPUT);
  ledcAttach(PIN_LCD_BL, 20000, 8);
  setBacklight(0);
  if (!gfx->begin()) return false;
  uiShow(false, -1);
  uiWake(millis());
  return true;
}

void uiShow(bool connected, int batteryPercent) {
  shownConnected = connected;
  flashing = false;
  gfx->fillScreen(COL_BG);

  char bat[8] = "--%";
  if (batteryPercent >= 0) snprintf(bat, sizeof(bat), "%d%%", batteryPercent);
  gfx->setTextSize(1);
  gfx->setTextColor(COL_TEXT);
  gfx->setCursor(SCREEN_W - 6 * strlen(bat) - 4, 5);
  gfx->print(bat);

  if (connected) {
    gfx->setCursor(4, 5);
    gfx->print("Connected");
    gfx->drawFastHLine(0, BAR_H - 1, SCREEN_W, COL_LINE);
    gfx->drawFastVLine(SCREEN_W / 2, BAR_H, SCREEN_H - BAR_H, COL_LINE);
    drawHalf(false, COL_BG);
    drawHalf(true, COL_BG);
  } else {
    centerText("Bluetooth", 44, 2, COL_ARROW);
    centerText("waiting...", 68, 1, COL_WARN);
    centerText(DEVICE_NAME, 92, 1, COL_TEXT);
  }
}

void uiFlash(bool right, uint32_t now) {
  if (!shownConnected) return;
  if (flashing && flashRight != right) drawHalf(flashRight, COL_BG);
  flashing = true;
  flashRight = right;
  flashMs = now;
  drawHalf(right, COL_FLASH);
}

void uiWake(uint32_t now) {
  lastActiveMs = now;
  setBacklight(BRIGHT_ON);
}

void uiTask(uint32_t now) {
  if (flashing && now - flashMs >= FLASH_MS) {
    flashing = false;
    drawHalf(flashRight, COL_BG);
  }
  const uint32_t idle = now - lastActiveMs;
  if (idle >= OFF_AFTER_MS) {
    setBacklight(0);
  } else if (idle >= DIM_AFTER_MS) {
    setBacklight(BRIGHT_DIM);
  }
}
