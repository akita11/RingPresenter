// Waveshare ESP32-S3-Touch-AMOLED-1.75C / 1.75（ESP32-S3、1.75インチ円形 466x466）
// アルミケースの1.75Cはplatformio.iniでWAVESHARE_175Cが定義される
#pragma once
#include <stdint.h>

#define DEVICE_NAME "CharmPresenter"

constexpr int SCREEN_W = 466;
constexpr int SCREEN_H = 466;
constexpr uint32_t TOUCH_INTERVAL_MS = 10;

constexpr int TAP_SLOP_PX = 8;  // これ以上動いたらタップではなくカーソル移動
// カーソルの倍率 = min(CURSOR_GAIN + CURSOR_ACCEL * 指の速度[px/ms], CURSOR_GAIN_MAX)
// 画素が細かい分、指の移動量に対する速さがT-QT C6と同程度になる値にしている
constexpr float CURSOR_GAIN = 1.2f;
constexpr float CURSOR_ACCEL = 5.1f;
constexpr float CURSOR_GAIN_MAX = 6.4f;

// 上下を逆に着けるときは1（表示とタッチをまとめて180度回す）
#define ROTATE_180 0
// タッチ座標の反転（表示に対してタッチの向きが合わないときに変更）
#define TOUCH_FLIP_X 1
#define TOUCH_FLIP_Y 1

constexpr uint8_t BRIGHT_ON = 160;  // 0-255
constexpr uint8_t BRIGHT_DIM = 30;

// ---- ピン配置 ----
constexpr int PIN_LCD_CS = 12;
constexpr int PIN_LCD_SCLK = 38;
constexpr int PIN_LCD_D0 = 4;
constexpr int PIN_LCD_D1 = 5;
constexpr int PIN_LCD_D2 = 6;
constexpr int PIN_LCD_D3 = 7;
constexpr int PIN_I2C_SDA = 15;
constexpr int PIN_I2C_SCL = 14;
constexpr int PIN_TP_INT = 11;
constexpr int PIN_BTN_BOOT = 0;    // 押すとLOW
#ifdef WAVESHARE_175C
constexpr int PIN_LCD_RST = 1;
constexpr int PIN_TP_RST = 2;
constexpr int PIN_PWR_STATE = 3;   // PWRボタンの状態。押すとHIGH
#else
constexpr int PIN_LCD_RST = 39;
constexpr int PIN_TP_RST = 40;
#endif
