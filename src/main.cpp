// タッチ液晶付きマイコンボードを使ったBLEプレゼンター（機種はplatformio.iniで選ぶ）
//   なぞる: カーソル移動 / 右半分タップ: 次のスライド / 左半分タップ: 前のスライド
//   ボタンのある機種では、ボタンでもスライドを送る／戻す
#include <Arduino.h>

#include "ble_presenter.h"
#include "buttons.h"
#include "config.h"
#include "gesture.h"
#include "power.h"
#include "touch.h"
#include "ui.h"

namespace {
constexpr uint32_t BUTTON_INTERVAL_MS = 5;
constexpr uint32_t BATTERY_INTERVAL_MS = 30000;

GestureDetector gesture;
uint32_t lastTouchMs = 0;
uint32_t lastBatteryMs = 0;
int battery = -1;
bool connected = false;

uint32_t lastButtonMs = 0;
uint8_t buttonRaw = 0xFF;    // 前回の読み取り値
uint8_t buttonState = 0xFF;  // 確定した状態。起動時に押されていたボタンは無視する

// 新しく押されたボタンのビットを返す（2回続けて同じ値なら確定）
uint8_t buttonsPressed() {
  const uint8_t raw = buttonsRead();
  uint8_t pressed = 0;
  if (raw == buttonRaw) {
    pressed = raw & ~buttonState;
    buttonState = raw;
  }
  buttonRaw = raw;
  return pressed;
}

void changeSlide(bool next, uint32_t now) {
  bleTapKey(next ? KEY_NEXT : KEY_PREV);
  uiFlash(next, now);
}
}  // namespace

void setup() {
  Serial.begin(115200);
  Serial.setTxTimeoutMs(0);  // USB未接続でもログ出力で止まらないようにする

  powerBegin();
  if (!uiBegin()) Serial.println("LCD: init failed");
  if (!touchBegin()) Serial.println("Touch: not responding");
  buttonsBegin();

  bleBegin(DEVICE_NAME);
  battery = batteryPercent();
  if (battery >= 0) bleSetBattery(battery);
  uiShow(false, battery);
  Serial.println(DEVICE_NAME " started");
}

void loop() {
  const uint32_t now = millis();

  if (now - lastTouchMs >= TOUCH_INTERVAL_MS) {
    lastTouchMs = now;
    const TouchPoint p = touchRead();
    if (p.down) uiWake(now);
    const Gesture g = gesture.update(p.down, p.x, p.y, now, p.contact);
    switch (g.type) {
      case GestureType::Move:
        bleMove(g.dx, g.dy);
        break;
      case GestureType::TapRight:
        changeSlide(true, now);
        break;
      case GestureType::TapLeft:
        changeSlide(false, now);
        break;
      case GestureType::None:
        break;
    }
  }
  if (now - lastButtonMs >= BUTTON_INTERVAL_MS) {
    lastButtonMs = now;
    const uint8_t pressed = buttonsPressed();
    if (pressed) uiWake(now);
    if (pressed & BTN_NEXT) changeSlide(true, now);
    if (pressed & BTN_PREV) changeSlide(false, now);
  }
  bleTask(now);

  if (bleReady() != connected) {
    connected = bleReady();
    uiShow(connected, battery);
    uiWake(now);
  }
  if (now - lastBatteryMs >= BATTERY_INTERVAL_MS) {
    lastBatteryMs = now;
    const int percent = batteryPercent();
    if (percent != battery) {
      battery = percent;
      if (battery >= 0) bleSetBattery(battery);
      uiShow(connected, battery);
    }
  }
  uiTask(now);
  delay(1);
}
