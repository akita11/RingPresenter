// CST9217 タッチコントローラ
#include "touch.h"

#include <Arduino.h>
#include <Wire.h>

#include "config.h"

namespace {
constexpr uint8_t ADDR = 0x5A;
constexpr uint8_t ACK = 0xAB;
constexpr uint32_t HOLD_MS = 60;  // 有効なデータが来ない間、直前の接触状態を保つ時間

TouchPoint last;
uint32_t lastValidMs = 0;

// 戻り値: 有効なデータを読めたか
bool readFrame(TouchPoint& p) {
  // 0xD000から: [0]ID/状態 [1]X上位 [2]Y上位 [3]X,Y下位4bit [4]ジェスチャ [5]点数 [6]ACK
  Wire.beginTransmission(ADDR);
  Wire.write(0xD0);
  Wire.write(0x00);
  if (Wire.endTransmission(false) != 0) return false;
  uint8_t d[7];
  if (Wire.requestFrom(ADDR, static_cast<uint8_t>(sizeof(d))) != sizeof(d)) return false;
  for (uint8_t& b : d) b = Wire.read();

  // 読み終えたことを伝える
  Wire.beginTransmission(ADDR);
  Wire.write(0xD0);
  Wire.write(0x00);
  Wire.write(ACK);
  Wire.endTransmission();

  if (d[6] != ACK || d[0] == ACK) return false;
  p = TouchPoint{};
  if ((d[5] & 0x7F) == 0 || (d[0] & 0x0F) != 0x06) return true;  // 離れた

  int x = (d[1] << 4) | (d[3] >> 4);
  int y = (d[2] << 4) | (d[3] & 0x0F);
  x = constrain(x, 0, SCREEN_W - 1);
  y = constrain(y, 0, SCREEN_H - 1);
  if (TOUCH_FLIP_X != ROTATE_180) x = SCREEN_W - 1 - x;
  if (TOUCH_FLIP_Y != ROTATE_180) y = SCREEN_H - 1 - y;
  p.down = true;
  p.x = x;
  p.y = y;
  return true;
}

}  // namespace

bool touchBegin() {
  pinMode(PIN_TP_INT, INPUT_PULLUP);
  pinMode(PIN_TP_RST, OUTPUT);
  digitalWrite(PIN_TP_RST, LOW);
  delay(10);
  digitalWrite(PIN_TP_RST, HIGH);
  delay(100);
  Wire.beginTransmission(ADDR);
  return Wire.endTransmission() == 0;
}

TouchPoint touchRead() {
  const uint32_t now = millis();
  TouchPoint p;
  if (readFrame(p)) {
    last = p;
    lastValidMs = now;
  } else if (now - lastValidMs >= HOLD_MS) {
    last.down = false;
  }
  return last;
}
