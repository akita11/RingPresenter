// PWRボタン（1.75Cの大ボタン）: 次へ / BOOTボタン（1.75Cの小ボタン）: 前へ
#include "buttons.h"

#include <Arduino.h>
#include <Wire.h>

#include "config.h"

namespace {

// PWRボタンは電源ICにつながっているが、押下状態だけは別に読める（押すとHIGH）
#ifdef WAVESHARE_175C
bool pwrPressed() { return digitalRead(PIN_PWR_STATE) == HIGH; }
#else
bool pwrPressed() {  // I/Oエキスパンダ TCA9554 のP4
  Wire.beginTransmission(0x20);
  Wire.write(0x00);
  if (Wire.endTransmission(false) != 0) return false;
  if (Wire.requestFrom(static_cast<uint8_t>(0x20), static_cast<uint8_t>(1)) != 1) return false;
  return Wire.read() & 0x10;
}
#endif

}  // namespace

void buttonsBegin() {
  pinMode(PIN_BTN_BOOT, INPUT_PULLUP);
#ifdef WAVESHARE_175C
  pinMode(PIN_PWR_STATE, INPUT);
#endif
}

uint8_t buttonsRead() {
  uint8_t b = 0;
  if (pwrPressed()) b |= BTN_NEXT;
  if (digitalRead(PIN_BTN_BOOT) == LOW) b |= BTN_PREV;
  return b;
}
