#include "power.h"

#include <Arduino.h>
#include <Wire.h>

#include "config.h"

namespace {

// 充電IC SGM41562（T-QT C6 V1.2）。V1.0/V1.1のETA4662は対象外で、何も設定しない
constexpr uint8_t PMU_ADDR = 0x03;
constexpr uint8_t PMU_ID = 0x04;

bool pmuRead(uint8_t reg, uint8_t& value) {
  Wire.beginTransmission(PMU_ADDR);
  Wire.write(reg);
  if (Wire.endTransmission(false) != 0) return false;
  if (Wire.requestFrom(PMU_ADDR, static_cast<uint8_t>(1)) != 1) return false;
  value = Wire.read();
  return true;
}

bool pmuUpdate(uint8_t reg, uint8_t clearMask, uint8_t setMask) {
  uint8_t v;
  if (!pmuRead(reg, v)) return false;
  Wire.beginTransmission(PMU_ADDR);
  Wire.write(reg);
  Wire.write((v & ~clearMask) | setMask);
  return Wire.endTransmission() == 0;
}

}  // namespace

void powerBegin() {
  pinMode(PIN_LED, INPUT_PULLUP);  // LED消灯
  pinMode(PIN_BACK_EN, OUTPUT);
  digitalWrite(PIN_BACK_EN, HIGH);
  delay(20);

  Wire.begin(PIN_I2C_SDA, PIN_I2C_SCL, 400000);
  Wire.setTimeOut(20);

  pinMode(PIN_BAT_EN, OUTPUT);
  digitalWrite(PIN_BAT_EN, HIGH);
  pinMode(PIN_BAT_ADC, INPUT);
  analogReadResolution(12);

  uint8_t id = 0;
  if (!pmuRead(0x0B, id) || id != PMU_ID) {
    Serial.println("PMU: SGM41562 not found");
    return;
  }
  // SGM41562はリセット後「充電停止・ウォッチドッグ160秒」なので、設定しないと充電されず、
  // ウォッチドッグの満了で電源が入り直す。充電電圧(4.2V)と充電電流は既定値のまま使う
  const bool ok = pmuUpdate(0x05, 0x60, 0x00)     // ウォッチドッグ停止
                  && pmuUpdate(0x06, 0x80, 0x00)  // NTC監視なし（電池は2線式でサーミスタがない）
                  && pmuUpdate(0x07, 0x00, 0x80)  // 同じNTC端子を使うPCB過熱保護も無効
                  && pmuUpdate(0x01, 0x08, 0x00); // 充電許可
  Serial.printf("PMU: SGM41562 %s\n", ok ? "OK" : "setup failed");
}

int batteryPercent() {
  digitalWrite(PIN_BAT_EN, LOW);
  delay(2);
  uint32_t mv = 0;
  for (int i = 0; i < 8; i++) mv += analogReadMilliVolts(PIN_BAT_ADC);
  digitalWrite(PIN_BAT_EN, HIGH);
  mv = mv / 8 * 2;

  if (mv < 2500) return -1;
  // リチウムポリマー電池のおおよその放電特性 {mV, %}
  static constexpr struct { uint16_t mv; uint8_t pct; } TABLE[] = {
      {3300, 0}, {3600, 10}, {3700, 25}, {3800, 50}, {3950, 75}, {4150, 100}};
  if (mv <= TABLE[0].mv) return 0;
  for (size_t i = 1; i < sizeof(TABLE) / sizeof(TABLE[0]); i++) {
    if (mv <= TABLE[i].mv) {
      const int span = TABLE[i].mv - TABLE[i - 1].mv;
      return TABLE[i - 1].pct +
             static_cast<int>(mv - TABLE[i - 1].mv) * (TABLE[i].pct - TABLE[i - 1].pct) / span;
    }
  }
  return 100;
}
