// 充電ICの初期化と電池残量
#pragma once

void powerBegin();     // Wire.begin()の後に呼ぶ
int batteryPercent();  // 0-100、電池電圧が読めなければ-1
