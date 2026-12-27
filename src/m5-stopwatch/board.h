// M5Stack StopWatch（ESP32-S3、1.75インチ円形 466x466）。ボタン以外のピン配置はM5Unifiedが持つ
#pragma once
#include <stdint.h>

#define DEVICE_NAME "StopWatchPresenter"

constexpr int SCREEN_W = 466;
constexpr int SCREEN_H = 466;
constexpr uint32_t TOUCH_INTERVAL_MS = 10;

constexpr int TAP_SLOP_PX = 8;  // これ以上動いたらタップではなくカーソル移動
// カーソルの倍率 = min(CURSOR_GAIN + CURSOR_ACCEL * 指の速度[px/ms], CURSOR_GAIN_MAX)
// 画素が細かい分、指の移動量に対する速さがT-QT C6と同程度になる値にしている
constexpr float CURSOR_GAIN = 1.2f;
constexpr float CURSOR_ACCEL = 5.1f;
constexpr float CURSOR_GAIN_MAX = 6.4f;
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

constexpr uint8_t BRIGHT_ON = 160;  // 0-255
constexpr uint8_t BRIGHT_DIM = 30;

// ---- ピン配置 ----
constexpr int PIN_BTN_A = 2;  // 押すとLOW
constexpr int PIN_BTN_B = 1;
