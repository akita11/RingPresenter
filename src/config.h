// RingPresenter 設定（ピン配置と操作感の調整）
#pragma once
#include <stdint.h>

#define DEVICE_NAME "RingPresenter"

// ---- 操作 ----
// HID Usage ID (Keyboard page)。0x4F=→, 0x50=←, 0x4E=PageDown, 0x4B=PageUp
constexpr uint8_t KEY_NEXT = 0x4F;
constexpr uint8_t KEY_PREV = 0x50;

constexpr int TAP_SLOP_PX = 6;             // これ以上動いたらタップではなくカーソル移動
constexpr uint32_t TAP_MAX_MS = 500;       // これより長く触れていたらタップとみなさない
constexpr uint32_t RELEASE_DEBOUNCE_MS = 25;  // 接触が一瞬切れても離したとみなさない時間
constexpr uint32_t DRAG_TAIL_MS = 150;     // 移動直後の再接触をタップとみなさない時間

// カーソルの倍率 = min(CURSOR_GAIN + CURSOR_ACCEL * 指の速度[px/ms], CURSOR_GAIN_MAX)
constexpr float CURSOR_GAIN = 1.5f;
constexpr float CURSOR_ACCEL = 8.0f;
constexpr float CURSOR_GAIN_MAX = 8.0f;

// ---- 装着の向き ----
// 指に着けたときに上下が逆なら1（表示とタッチをまとめて180度回す）
#define ROTATE_180 0
// タッチ座標の反転（表示に対してタッチの向きが合わないときに変更）
#define TOUCH_FLIP_X 0
#define TOUCH_FLIP_Y 0

// ---- バックライト ----
constexpr uint32_t DIM_AFTER_MS = 10000;   // 無操作でこの時間たったら減光
constexpr uint32_t OFF_AFTER_MS = 60000;   // さらに無操作なら消灯（操作は有効のまま）
constexpr uint8_t BRIGHT_ON = 200;         // 0-255
constexpr uint8_t BRIGHT_DIM = 30;

// ---- T-QT C6 ピン配置 ----
constexpr int SCREEN_W = 128;
constexpr int SCREEN_H = 128;
constexpr int PIN_LCD_CS = 14;
constexpr int PIN_LCD_DC = 19;
constexpr int PIN_LCD_SCLK = 18;
constexpr int PIN_LCD_MOSI = 15;
constexpr int PIN_LCD_RST = 20;
constexpr int PIN_LCD_BL = 2;       // LOWで点灯
constexpr int PIN_I2C_SDA = 21;
constexpr int PIN_I2C_SCL = 22;
constexpr int PIN_TP_RST = 23;
constexpr int PIN_TP_INT = 7;
constexpr int PIN_BAT_EN = 8;       // LOWで電池電圧の分圧回路が有効
constexpr int PIN_BAT_ADC = 6;      // 電池電圧の1/2
constexpr int PIN_BACK_EN = 3;      // 電池基板V1.2の電源（V1.0/V1.1ではIMUのアドレス選択）
constexpr int PIN_LED = 9;          // LOWで点灯（BOOTボタンと共用）
