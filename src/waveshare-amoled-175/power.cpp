#include "power.h"

#include <Arduino.h>
#include <Wire.h>

#include "config.h"

namespace {

// 充電・電源IC AXP2101。充電は既定の設定で動くため、残量を読むだけにする
constexpr uint8_t PMU_ADDR = 0x34;
constexpr uint8_t REG_STATUS1 = 0x00;    // bit3: 電池あり
constexpr uint8_t REG_BAT_PERCENT = 0xA4;

bool pmuRead(uint8_t reg, uint8_t& value) {
  Wire.beginTransmission(PMU_ADDR);
  Wire.write(reg);
  if (Wire.endTransmission(false) != 0) return false;
  if (Wire.requestFrom(PMU_ADDR, static_cast<uint8_t>(1)) != 1) return false;
  value = Wire.read();
  return true;
}

}  // namespace

void powerBegin() {
  Wire.begin(PIN_I2C_SDA, PIN_I2C_SCL, 400000);
  Wire.setTimeOut(20);
}

int batteryPercent() {
  uint8_t status, percent;
  if (!pmuRead(REG_STATUS1, status) || !(status & 0x08)) return -1;
  if (!pmuRead(REG_BAT_PERCENT, percent) || percent > 100) return -1;
  return percent;
}
