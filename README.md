# NodeMCU NTP Digital Clock

NodeMCU（ESP8266）と0.91インチOLEDディスプレイを使用した、インターネット同期（NTP）のデジタル時計です。
Wi-Fi経由で自動的に正確な時刻を取得するため、手動での時刻合わせが不要です。

## 🛠 主な機能
- **自動時刻同期**: NTPサーバー（ntp.nict.jp）から日本標準時（JST）を取得
- **コンパクト表示**: 0.91インチOLED（SSD1306）に合わせたシンプルなレイアウト

## 🔌 必要なパーツ ＆ 配線 (Wiring)
- NodeMCU (ESP8266)
- 0.91インチ OLED ディスプレイ (SSD1306 / I2C接続)

| OLED Pin | NodeMCU Pin | 役割 |
| :--- | :--- | :--- |
| **GND** | GND | 電源マイナス |
| **VCC** | 3V3 | 電源プラス (3.3V) |
| **SCL** | **D1** | I2C クロック |
| **SDA** | **D2** | I2C データ |

## 💻 開発環境・必要ライブラリ
Arduino IDEを使用して開発しました。事前に以下のライブラリをインストールする必要があります。

- **Adafruit SSD1306** (＆ Adafruit GFX Library)
- **NTPClient** (by Fabrice Weinberg)

## 🚀 使い方
1. コード内の `YOUR_WIFI_SSID` と `YOUR_WIFI_PASSWORD` を、お使いのWi-Fi環境に合わせて書き換えます。
2. Arduino IDEからNodeMCUにスケッチを書き込みます。
3. 起動後、Wi-Fiに接続されると自動的に時刻が表示されます。
