// 全機種共通の設定。機種ごとの設定（名前・ピン配置・カーソル速度など）は各フォルダのboard.h
#pragma once
#include <stdint.h>

#include "board.h"

// ---- 操作 ----
// HID Usage ID (Keyboard page)。0x4F=→, 0x50=←, 0x4E=PageDown, 0x4B=PageUp
constexpr uint8_t KEY_NEXT = 0x4F;
constexpr uint8_t KEY_PREV = 0x50;

constexpr uint32_t TAP_MAX_MS = 500;       // これより長く触れていたらタップとみなさない
constexpr uint32_t RELEASE_DEBOUNCE_MS = 25;  // 接触が一瞬切れても離したとみなさない時間
constexpr uint32_t DRAG_TAIL_MS = 150;     // 移動直後の再接触をタップとみなさない時間

// ---- 画面の明るさ（値はboard.hのBRIGHT_ON, BRIGHT_DIM） ----
constexpr uint32_t DIM_AFTER_MS = 10000;   // 無操作でこの時間たったら減光
constexpr uint32_t OFF_AFTER_MS = 60000;   // さらに無操作なら消灯（操作は有効のまま）
