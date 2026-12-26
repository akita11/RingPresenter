// RingPresenter - LilyGO T-QT C6を使ったBLEプレゼンター
//   なぞる: カーソル移動 / 右半分タップ: 次のスライド / 左半分タップ: 前のスライド
#include <Arduino.h>
#include <Wire.h>

#include "ble_presenter.h"
#include "config.h"
#include "gesture.h"
#include "power.h"
#include "touch.h"
#include "ui.h"

namespace {
constexpr uint32_t TOUCH_INTERVAL_MS = 8;
constexpr uint32_t BATTERY_INTERVAL_MS = 30000;

GestureDetector gesture;
uint32_t lastTouchMs = 0;
uint32_t lastBatteryMs = 0;
int battery = -1;
bool connected = false;
}  // namespace

void setup() {
  Serial.begin(115200);
  Serial.setTxTimeoutMs(0);  // USB未接続でもログ出力で止まらないようにする

  pinMode(PIN_LED, INPUT_PULLUP);  // LED消灯
  pinMode(PIN_BACK_EN, OUTPUT);
  digitalWrite(PIN_BACK_EN, HIGH);
  delay(20);

  Wire.begin(PIN_I2C_SDA, PIN_I2C_SCL, 400000);
  Wire.setTimeOut(20);
  powerBegin();
  if (!uiBegin()) Serial.println("LCD: init failed");
  if (!touchBegin()) Serial.println("Touch: CST816T not responding");

  bleBegin(DEVICE_NAME);
  battery = batteryPercent();
  if (battery >= 0) bleSetBattery(battery);
  uiShow(false, battery);
  Serial.println("RingPresenter started");
}

void loop() {
  const uint32_t now = millis();

  if (now - lastTouchMs >= TOUCH_INTERVAL_MS) {
    lastTouchMs = now;
    const TouchPoint p = touchRead();
    if (p.down) uiWake(now);
    const Gesture g = gesture.update(p.down, p.x, p.y, now);
    switch (g.type) {
      case GestureType::Move:
        bleMove(g.dx, g.dy);
        break;
      case GestureType::TapRight:
        bleTapKey(KEY_NEXT);
        uiFlash(true, now);
        break;
      case GestureType::TapLeft:
        bleTapKey(KEY_PREV);
        uiFlash(false, now);
        break;
      case GestureType::None:
        break;
    }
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
