// Aボタン（黄）: 前へ / Bボタン（青）: 次へ
// M5.update()はタッチも読んでしまいtouchRead()と競合するため、端子を直接読む
#include "buttons.h"

#include <Arduino.h>

#include "config.h"

void buttonsBegin() {
  pinMode(PIN_BTN_A, INPUT_PULLUP);
  pinMode(PIN_BTN_B, INPUT_PULLUP);
}

uint8_t buttonsRead() {
  uint8_t b = 0;
  if (digitalRead(PIN_BTN_A) == LOW) b |= BTN_PREV;
  if (digitalRead(PIN_BTN_B) == LOW) b |= BTN_NEXT;
  return b;
}
