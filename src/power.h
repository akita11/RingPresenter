// 電源まわりとボードの初期化（実装は機種ごとのフォルダ）
#pragma once

void powerBegin();     // 最初に呼ぶ。I2Cバスの初期化も含む
int batteryPercent();  // 0-100、電池がないなど読めなければ-1
