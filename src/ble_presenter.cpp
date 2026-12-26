#include "ble_presenter.h"

#include <Arduino.h>
#include <NimBLEDevice.h>
#include <NimBLEHIDDevice.h>

#include <atomic>

namespace {

constexpr uint8_t ID_MOUSE = 1;
constexpr uint8_t ID_KEYBOARD = 2;
constexpr uint32_t MOUSE_INTERVAL_MS = 12;
constexpr uint32_t KEY_HOLD_MS = 20;

uint8_t reportMap[] = {
    // マウス: ボタン3個、X/Yは8bit相対値
    0x05, 0x01,           // Usage Page (Generic Desktop)
    0x09, 0x02,           // Usage (Mouse)
    0xA1, 0x01,           // Collection (Application)
    0x85, ID_MOUSE,       //   Report ID
    0x09, 0x01,           //   Usage (Pointer)
    0xA1, 0x00,           //   Collection (Physical)
    0x05, 0x09,           //     Usage Page (Button)
    0x19, 0x01, 0x29, 0x03,  //  Usage Min/Max (1-3)
    0x15, 0x00, 0x25, 0x01,  //  Logical Min/Max (0-1)
    0x95, 0x03, 0x75, 0x01,  //  3 x 1bit
    0x81, 0x02,           //     Input (Data, Var, Abs)
    0x95, 0x01, 0x75, 0x05,  //  padding 5bit
    0x81, 0x03,           //     Input (Const)
    0x05, 0x01,           //     Usage Page (Generic Desktop)
    0x09, 0x30, 0x09, 0x31,  //  Usage (X), (Y)
    0x15, 0x81, 0x25, 0x7F,  //  Logical Min/Max (-127..127)
    0x95, 0x02, 0x75, 0x08,  //  2 x 8bit
    0x81, 0x06,           //     Input (Data, Var, Rel)
    0xC0,                 //   End Collection
    0xC0,                 // End Collection

    // キーボード: 修飾キー8bit + 予約 + キー6個
    0x05, 0x01,           // Usage Page (Generic Desktop)
    0x09, 0x06,           // Usage (Keyboard)
    0xA1, 0x01,           // Collection (Application)
    0x85, ID_KEYBOARD,    //   Report ID
    0x05, 0x07,           //   Usage Page (Keyboard)
    0x19, 0xE0, 0x29, 0xE7,  // Usage Min/Max (modifiers)
    0x15, 0x00, 0x25, 0x01,  // Logical Min/Max (0-1)
    0x95, 0x08, 0x75, 0x01,  // 8 x 1bit
    0x81, 0x02,           //   Input (Data, Var, Abs)
    0x95, 0x01, 0x75, 0x08,  // reserved byte
    0x81, 0x03,           //   Input (Const)
    0x19, 0x00, 0x29, 0x65,  // Usage Min/Max (0-101)
    0x15, 0x00, 0x25, 0x65,  // Logical Min/Max (0-101)
    0x95, 0x06, 0x75, 0x08,  // 6 x 8bit
    0x81, 0x00,           //   Input (Data, Array)
    0xC0,                 // End Collection
};

NimBLEHIDDevice* hid = nullptr;
NimBLECharacteristic* mouseInput = nullptr;
NimBLECharacteristic* keyInput = nullptr;
// NimBLEのタスクから書き換わる
std::atomic<bool> ready{false};
std::atomic<bool> mouseSubscribed{false};
std::atomic<bool> keySubscribed{false};

// 以下はloop()側からだけ触る
float moveX = 0, moveY = 0;
uint32_t lastMouseMs = 0;
uint8_t keyQueue[8];
uint8_t keyCount = 0;
bool keyDown = false;
uint32_t keyDownMs = 0;

class ServerCallbacks : public NimBLEServerCallbacks {
  void onConnect(NimBLEServer*, NimBLEConnInfo& info) override {
    Serial.println("BLE: connected");
    NimBLEDevice::startSecurity(info.getConnHandle());
  }
  void onAuthenticationComplete(NimBLEConnInfo& info) override {
    Serial.printf("BLE: %s\n", info.isEncrypted() ? "encrypted" : "pairing failed");
    if (info.isEncrypted()) {
      ready = true;
    } else {
      NimBLEDevice::getServer()->disconnect(info);
    }
  }
  void onDisconnect(NimBLEServer*, NimBLEConnInfo&, int reason) override {
    ready = false;
    mouseSubscribed = false;
    keySubscribed = false;
    Serial.printf("BLE: disconnected (0x%X)\n", reason);
  }
} serverCallbacks;

// ホストが通知を有効にする前の送信は届かないため、有効になったかを記録する
class InputCallbacks : public NimBLECharacteristicCallbacks {
  void onSubscribe(NimBLECharacteristic* chr, NimBLEConnInfo&, uint16_t value) override {
    (chr == mouseInput ? mouseSubscribed : keySubscribed) = (value & 1) != 0;
  }
} inputCallbacks;

bool sendKey(uint8_t usage) {
  const uint8_t report[8] = {0, 0, usage, 0, 0, 0, 0, 0};
  return keyInput->notify(report, sizeof(report));
}

}  // namespace

void bleBegin(const char* name) {
  NimBLEDevice::init(name);
  NimBLEDevice::setSecurityAuth(true, false, true);  // bonding, MITMなし, Secure Connections
  NimBLEDevice::setSecurityIOCap(BLE_HS_IO_NO_INPUT_OUTPUT);

  NimBLEServer* server = NimBLEDevice::createServer();
  server->setCallbacks(&serverCallbacks, false);
  server->advertiseOnDisconnect(true);

  hid = new NimBLEHIDDevice(server);
  hid->setManufacturer("akita11");
  hid->setPnp(0x01, 0x02E5, 0x0001, 0x0100);  // Bluetooth SIGの企業ID: Espressif
  hid->setHidInfo(0x00, 0x02);                // Normally Connectable
  hid->setReportMap(reportMap, sizeof(reportMap));
  mouseInput = hid->getInputReport(ID_MOUSE);
  keyInput = hid->getInputReport(ID_KEYBOARD);
  mouseInput->setCallbacks(&inputCallbacks);
  keyInput->setCallbacks(&inputCallbacks);
  hid->setBatteryLevel(100);
  server->start();

  NimBLEAdvertising* adv = NimBLEDevice::getAdvertising();
  adv->setName(name);
  adv->setAppearance(0x03C0);  // Generic HID
  adv->addServiceUUID(hid->getHidService()->getUUID());
  adv->start();
}

bool bleReady() { return ready && mouseSubscribed && keySubscribed; }

void bleMove(float dx, float dy) {
  moveX += dx;
  moveY += dy;
}

void bleTapKey(uint8_t usage) {
  if (keyCount < sizeof(keyQueue)) keyQueue[keyCount++] = usage;
}

void bleSetBattery(uint8_t percent) { hid->setBatteryLevel(percent, ready); }

void bleTask(uint32_t now) {
  if (!bleReady()) {
    moveX = moveY = 0;
    keyCount = 0;
    keyDown = false;
    return;
  }

  // キー: 送信に失敗したら次の周期で再送する（押しっぱなしや取りこぼしを防ぐ）
  if (keyDown) {
    if (now - keyDownMs >= KEY_HOLD_MS && sendKey(0)) keyDown = false;
  } else if (keyCount > 0 && sendKey(keyQueue[0])) {
    keyDown = true;
    keyDownMs = now;
    memmove(keyQueue, keyQueue + 1, --keyCount);
  }

  // マウス: 送れなかった分と端数は次回に持ち越す
  if (now - lastMouseMs >= MOUSE_INTERVAL_MS) {
    const int8_t dx = constrain(static_cast<int>(moveX), -127, 127);
    const int8_t dy = constrain(static_cast<int>(moveY), -127, 127);
    if (dx != 0 || dy != 0) {
      const uint8_t report[3] = {0, static_cast<uint8_t>(dx), static_cast<uint8_t>(dy)};
      if (mouseInput->notify(report, sizeof(report))) {
        moveX -= dx;
        moveY -= dy;
      }
      lastMouseMs = now;
    }
  }
}
