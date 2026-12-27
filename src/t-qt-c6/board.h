// LilyGO T-QT C6（ESP32-C6、0.85インチ 128x128）
#pragma once
#include <stdint.h>

#define DEVICE_NAME "RingPresenter"

constexpr int SCREEN_W = 128;
constexpr int SCREEN_H = 128;
constexpr uint32_t TOUCH_INTERVAL_MS = 8;

constexpr int TAP_SLOP_PX = 6;  // これ以上動いたらタップではなくカーソル移動
// カーソルの倍率 = min(CURSOR_GAIN + CURSOR_ACCEL * 指の速度[px/ms], CURSOR_GAIN_MAX)
constexpr float CURSOR_GAIN = 1.5f;
constexpr float CURSOR_ACCEL = 8.0f;
constexpr float CURSOR_GAIN_MAX = 8.0f;
// 指の位置の平滑化（0で使わない）
constexpr float CURSOR_SMOOTH_HZ = 0;
constexpr float CURSOR_SMOOTH_BETA = 0;
constexpr float CURSOR_SPEED_HZ = 0;
constexpr float CURSOR_DEADBAND_PX = 0;

// 上下を逆に着けるときは1（表示とタッチをまとめて180度回す）
#define ROTATE_180 0
// タッチ座標の反転（表示に対してタッチの向きが合わないときに変更）
#define TOUCH_FLIP_X 0
#define TOUCH_FLIP_Y 0

constexpr uint8_t BRIGHT_ON = 200;  // 0-255
constexpr uint8_t BRIGHT_DIM = 30;

// ---- ピン配置 ----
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
