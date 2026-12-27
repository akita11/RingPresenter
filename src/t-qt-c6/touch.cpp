#include "touch.h"

#include <Arduino.h>
#include <Wire.h>

#include "config.h"

namespace {
constexpr uint8_t ADDR = 0x15;
constexpr uint8_t REG_FINGER_NUM = 0x02;     // 以降 XH, XL, YH, YL
constexpr uint8_t REG_DIS_AUTO_SLEEP = 0xFE;  // 0以外で自動スリープ禁止
}  // namespace

bool touchBegin() {
  pinMode(PIN_TP_INT, INPUT_PULLUP);
  pinMode(PIN_TP_RST, OUTPUT);
  digitalWrite(PIN_TP_RST, LOW);
  delay(20);
  digitalWrite(PIN_TP_RST, HIGH);
  delay(100);

  // 自動スリープ中はI2Cに応答せず最初のタップを取りこぼすことがあるため禁止する
  Wire.beginTransmission(ADDR);
  Wire.write(REG_DIS_AUTO_SLEEP);
  Wire.write(0x01);
  return Wire.endTransmission() == 0;
}

TouchPoint touchRead() {
  TouchPoint p;
  Wire.beginTransmission(ADDR);
  Wire.write(REG_FINGER_NUM);
  if (Wire.endTransmission(false) != 0) return p;
  if (Wire.requestFrom(ADDR, static_cast<uint8_t>(5)) != 5) return p;
  uint8_t d[5];
  for (uint8_t& b : d) b = Wire.read();

  const uint8_t fingers = d[0] & 0x0F;
  if (fingers == 0 || fingers == 0x0F) return p;
  int x = ((d[1] & 0x0F) << 8) | d[2];
  int y = ((d[3] & 0x0F) << 8) | d[4];
  x = constrain(x, 0, SCREEN_W - 1);
  y = constrain(y, 0, SCREEN_H - 1);
  if (TOUCH_FLIP_X != ROTATE_180) x = SCREEN_W - 1 - x;
  if (TOUCH_FLIP_Y != ROTATE_180) y = SCREEN_H - 1 - y;
  p.down = true;
  p.x = x;
  p.y = y;
  return p;
}
