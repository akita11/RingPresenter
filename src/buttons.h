// 物理ボタン（読み取りは機種ごとのフォルダ）
#pragma once
#include <stdint.h>

constexpr uint8_t BTN_NEXT = 0x01;  // 次のスライド
constexpr uint8_t BTN_PREV = 0x02;  // 前のスライド

void buttonsBegin();
uint8_t buttonsRead();  // 押されているボタンのビットの和
