#include <ESP8266WiFi.h>
#include <WiFiUdp.h>
#include <NTPClient.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// Wi-Fi設定（ご自身の環境に合わせてね！）
const char* ssid     = "YOUR_WIFI_SSID";
const char* password = "YOUR_WIFI_PASSWORD";

// OLEDの設定（0.91インチは通常128x32ピクセル）
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 32
#define OLED_RESET    -1
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

// NTPの設定（日本標準時: UTC+9時間 = 32400秒）
WiFiUDP ntpUDP;
NTPClient timeClient(ntpUDP, "ntp.nict.jp", 32400, 60000);

void setup() {
  Serial.begin(115200);

  // OLEDの初期化
  if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) { // 画面が見えない時は0x3Dも試してみて
    Serial.println(F("OLEDが見つかりません。配線を確認してね！"));
    for(;;);
  }
  
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0,0);
  display.println("Connecting to WiFi...");
  display.display();

  // Wi-Fi接続
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  // NTP開始
  timeClient.begin();
}

void loop() {
  timeClient.update();

  // 画面をクリアして、時間を大きく表示！
  display.clearDisplay();
  display.setTextSize(2); // 文字サイズを大きめに
  display.setCursor(15, 8); // 表示位置の調整
  
  // 「時:分:秒」のフォーマットで取得して表示
  display.println(timeClient.getFormattedTime());
  display.display();

  delay(1000); // 1秒ごとに更新
}