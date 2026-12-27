// CST9217 タッチコントローラ
#include "touch.h"

#include <Arduino.h>
#include <Wire.h>

#include "config.h"

namespace {
constexpr uint8_t ADDR = 0x5A;
constexpr uint8_t ACK = 0xAB;
constexpr int MAX_FINGERS = 2;
constexpr uint32_t STALE_MS = 25;  // これより長く接触データが来なければ離れたとみなす
constexpr int NO_ID = -1;

// 1回の読み取り間隔でこれより大きく動いたら、指を置き直したとみなす
constexpr int JUMP_PX = 40;
constexpr int JUMP_PX_PER_MS = 6;

struct Finger {
  int id;
  int x, y;
};

TouchPoint last;
int trackedId = NO_ID;     // 追っている指
uint16_t knownIds = 0;     // 前回触れていた指のビット
uint32_t lastTouchMs = 0;  // 最後に接触データを受け取った時刻

// 触れている指の数を返す。読めなければ0
int readFingers(Finger* f) {
  // 0xD000から: 1本目[0]-[4]、[5]点数、[6]ACK、2本目[7]-[11]
  // 各指は [0]ID/状態 [1]X上位 [2]Y上位 [3]X,Y下位4bit
  Wire.beginTransmission(ADDR);
  Wire.write(0xD0);
  Wire.write(0x00);
  if (Wire.endTransmission(false) != 0) return 0;
  uint8_t d[12];
  if (Wire.requestFrom(ADDR, static_cast<uint8_t>(sizeof(d))) != sizeof(d)) return 0;
  for (uint8_t& b : d) b = Wire.read();

  // 読み終えたことを伝える
  Wire.beginTransmission(ADDR);
  Wire.write(0xD0);
  Wire.write(0x00);
  Wire.write(ACK);
  Wire.endTransmission();

  if (d[6] != ACK || d[0] == ACK) return 0;
  const int slots = min(d[5] & 0x7F, MAX_FINGERS);
  int n = 0;
  for (int i = 0; i < slots; i++) {
    const uint8_t* p = d + (i == 0 ? 0 : 7);
    if ((p[0] & 0x0F) != 0x06) continue;  // 6: 触れている
    int x = (p[1] << 4) | (p[3] >> 4);
    int y = (p[2] << 4) | (p[3] & 0x0F);
    x = constrain(x, 0, SCREEN_W - 1);
    y = constrain(y, 0, SCREEN_H - 1);
    if (TOUCH_FLIP_X != ROTATE_180) x = SCREEN_W - 1 - x;
    if (TOUCH_FLIP_Y != ROTATE_180) y = SCREEN_H - 1 - y;
    f[n++] = {p[0] >> 4, x, y};
  }
  return n;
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
  Finger f[MAX_FINGERS];
  const int n = readFingers(f);

  if (n == 0) {
    // 短い途切れで指の対応を忘れないよう、少し待ってから離れたことにする
    if (now - lastTouchMs > STALE_MS) {
      trackedId = NO_ID;
      knownIds = 0;
    }
    last.down = false;
    return last;
  }

  // 後から触れた指を優先する（本体を持つ手が画面の端に触れたままでも操作できるように）
  uint16_t ids = 0;
  const Finger* tracked = nullptr;
  for (int i = 0; i < n; i++) {
    ids |= 1u << f[i].id;
    if (f[i].id == trackedId && tracked == nullptr) tracked = &f[i];
  }
  bool replaced = false;
  for (int i = 0; i < n; i++) {
    if (!(knownIds & (1u << f[i].id))) {
      tracked = &f[i];
      replaced = true;
    }
  }
  if (tracked != nullptr && !replaced) {
    const int dx = tracked->x - last.x, dy = tracked->y - last.y;
    const int limit = JUMP_PX + JUMP_PX_PER_MS * static_cast<int>(now - lastTouchMs);
    replaced = dx * dx + dy * dy > limit * limit;
  }
  knownIds = ids;
  lastTouchMs = now;

  if (tracked == nullptr) {  // 追っていた指が離れ、前から触れていた別の指だけが残った
    trackedId = NO_ID;
    last.down = false;
    return last;
  }
  if (replaced) last.contact++;
  trackedId = tracked->id;
  last.down = true;
  last.x = tracked->x;
  last.y = tracked->y;
  return last;
}
