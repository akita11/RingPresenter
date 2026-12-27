# RingPresenter

LilyGO T-QT C6（ESP32-C6、0.85インチタッチ液晶）を使った、Bluetooth接続のプレゼン用デバイス。
BLE HIDのマウス＋キーボードとして動作するため、PC側に専用ソフトは不要。

※「T-QT C6」は日本の「技適」をとっていない機種ですので、日本での使用はできません。

## 操作

| 操作 | 動作 | 送信内容 |
|---|---|---|
| 画面をなぞる | カーソル移動 | マウス移動 |
| 右半分をタップ | 次のスライド | → キー |
| 左半分をタップ | 前のスライド | ← キー |

- 0.5秒より長く触れて離した場合と、なぞった直後（0.15秒以内）の再接触は、タップとして扱わない
- 無操作10秒で減光、60秒で消灯する。消灯中のタップやなぞりもそのまま有効

## ビルドと書き込み

[PlatformIO](https://platformio.org/)を使用する。

```
pio run -t upload
pio device monitor
```

- USB-Cで接続する。書き込めないときは、BOOTボタンを押しながらRESETを押してから書き込む
- 液晶コントローラがST7735の基板では `-e t-qt-c6-st7735` を付ける（既定はGC9107）
- ESP32-C6のArduino環境のため、[pioarduino](https://github.com/pioarduino/platform-espressif32)版のプラットフォームを使用する

## 接続

PCのBluetooth設定で `RingPresenter` を選んでペアリングする。接続すると画面に左右の矢印が表示される。
次回からは自動で再接続する。別のPCで使うときは、接続中のPCのBluetoothを切ってからペアリングする。

## 調整

`src/config.h` で変更する。

| 項目 | 内容 |
|---|---|
| `TOUCH_FLIP_X`, `TOUCH_FLIP_Y` | カーソルやタップの向きが逆のとき、その軸の値を変える |
| `ROTATE_180` | 指に着けたときに上下が逆なら1（表示とタッチの両方が回転） |
| `CURSOR_GAIN`, `CURSOR_ACCEL`, `CURSOR_GAIN_MAX` | カーソルの速さと加速 |
| `TAP_SLOP_PX`, `TAP_MAX_MS` | タップとなぞりの判定 |
| `KEY_NEXT`, `KEY_PREV` | 送信するキー（PageDown/PageUpなどに変更可） |

## 電源

- 基板V1.2の充電IC（SGM41562）はリセット後に充電が止まっているため、起動時に充電を有効にする
- V1.0/V1.1の充電IC（ETA4662）には設定を行わない
- スリープには対応していない

## 構成

| ファイル | 内容 |
|---|---|
| `src/main.cpp` | 全体の流れ |
| `src/config.h` | ピン配置と調整値 |
| `src/gesture.*` | なぞり／タップの判定 |
| `src/touch.*` | タッチコントローラ（CST816T） |
| `src/ble_presenter.*` | BLE HID |
| `src/ui.*` | 画面表示とバックライト |
| `src/power.*` | 充電ICの設定と電池残量 |

## ライセンス

MIT License
