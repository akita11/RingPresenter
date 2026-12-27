# RingPresenter

タッチ液晶付きのマイコンボードを使った、Bluetooth接続のプレゼン用デバイス。
BLE HIDのマウス＋キーボードとして動作するため、PC側に専用ソフトは不要。

## 対応機種

| 環境名（`platformio.ini`） | ボード | Bluetoothデバイス名 |
|---|---|---|
| `t-qt-c6` | LilyGO T-QT C6（ESP32-C6、0.85インチ） | RingPresenter |
| `t-qt-c6-st7735` | 同上、液晶コントローラがST7735の基板 | RingPresenter |
| `waveshare-amoled-175c` | Waveshare ESP32-S3-Touch-AMOLED-1.75C（1.75インチ円形、アルミケース） | CharmPresenter |
| `waveshare-amoled-175` | Waveshare ESP32-S3-Touch-AMOLED-1.75 / 1.75-B / 1.75-G（1.75Cとはピン配置が異なる） | CharmPresenter |
| `m5-stopwatch` | M5Stack StopWatch（1.75インチ円形） | StopWatchPresenter |
※「T-QT C6」は日本の「技適」をとっていない機種ですので、日本での使用はできません。

## 操作

| 操作 | 動作 | 送信内容 |
|---|---|---|
| 画面をなぞる | カーソル移動 | マウス移動 |
| 右半分をタップ | 次のスライド | → キー |
| 左半分をタップ | 前のスライド | ← キー |

ボタンのある機種では、ボタンでも操作できる（押した時点で送信する）。

| 機種 | 次のスライド | 前のスライド |
|---|---|---|
| Waveshare 1.75C | 大ボタン（PWR） | 小ボタン（BOOT） |
| Waveshare 1.75 | PWRボタン | BOOTボタン |
| StopWatch | Bボタン（青） | Aボタン（黄） |

- WaveshareのPWRボタンは電源ボタンを兼ねるため、電源を切る長押しでも、押した時点で1枚送る
- 0.5秒より長く触れて離した場合と、なぞった直後（0.15秒以内）の再接触は、タップとして扱わない
- 無操作10秒で減光、60秒で消灯する。消灯中のタップやなぞりもそのまま有効

## ビルドと書き込み

[PlatformIO](https://platformio.org/)を使用する。機種は `platformio.ini` の `default_envs` で切り替えるか、`-e` で指定する。

```
pio run -t upload                   # default_envsの機種
pio run -e m5-stopwatch -t upload   # 機種を指定
pio device monitor
```

USB-Cで接続する。書き込めないときは、次の操作で書き込みモードにする。

| 機種 | 操作 |
|---|---|
| T-QT C6 | BOOTボタンを押しながらRESETを押す |
| Waveshare | 電源を切り、BOOTボタン（1.75Cは小ボタン）を押しながらUSB-Cを接続する |
| StopWatch | 電源ボタンを、緑のLEDが点滅するまで長押しして離す |

ESP32-C6のArduino環境のため、[pioarduino](https://github.com/pioarduino/platform-espressif32)版のプラットフォームを使用する。

## 接続

PCのBluetooth設定で上の表のデバイス名を選んでペアリングする。接続すると画面に左右の矢印が表示される。
次回からは自動で再接続する。別のPCで使うときは、接続中のPCのBluetoothを切ってからペアリングする。

## 調整

機種ごとの設定は `src/<環境名>/board.h` にある（`t-qt-c6-st7735` は `src/t-qt-c6`、`waveshare-amoled-175c` は `src/waveshare-amoled-175`）。

| 項目 | 内容 |
|---|---|
| `DEVICE_NAME` | Bluetoothデバイス名（18文字以内） |
| `TOUCH_FLIP_X`, `TOUCH_FLIP_Y` | カーソルやタップの向きが逆のとき、その軸の値を変える |
| `ROTATE_180` | 上下を逆に着けるときは1（表示とタッチの両方が回転） |
| `CURSOR_GAIN`, `CURSOR_ACCEL`, `CURSOR_GAIN_MAX` | カーソルの速さと加速 |
| `CURSOR_SMOOTH_HZ`, `CURSOR_SMOOTH_BETA`, `CURSOR_SPEED_HZ`, `CURSOR_DEADBAND_PX` | カーソルのふらつき防止（Waveshareのみ使用） |
| `TAP_SLOP_PX` | タップとなぞりを分ける移動量 |
| `BRIGHT_ON`, `BRIGHT_DIM` | 画面の明るさ |

送信するキー（`KEY_NEXT`, `KEY_PREV`）、タップの判定時間、減光・消灯までの時間は全機種共通で、`src/config.h` にある。

## 電源

- T-QT C6: 基板V1.2の充電IC（SGM41562）はリセット後に充電が止まっているため、起動時に充電を有効にする。
  V1.0/V1.1の充電IC（ETA4662）には設定を行わない
- Waveshare: 充電IC（AXP2101）の設定は変更せず、電池残量だけを読む
- StopWatch: M5Unifiedに任せる
- スリープには対応していない

## 構成

| ファイル | 内容 |
|---|---|
| `src/main.cpp` | 全体の流れ |
| `src/config.h` | 全機種共通の設定 |
| `src/gesture.*` | なぞり／タップの判定 |
| `src/ble_presenter.*` | BLE HID |
| `src/touch.h`, `src/buttons.h`, `src/power.h`, `src/ui.h` | 機種ごとに実装する関数の宣言 |
| `src/round/` | 円形画面の機種で共通の画面表示 |
| `src/t-qt-c6/`, `src/waveshare-amoled-175/`, `src/m5-stopwatch/` | 機種ごとの設定と実装 |

## ライセンス

MIT License
