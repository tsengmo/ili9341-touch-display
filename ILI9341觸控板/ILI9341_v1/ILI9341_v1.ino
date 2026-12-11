#include <SPI.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ILI9341.h>
#include <XPT2046_Touchscreen.h>

// 定義顯示器控制接腳
#define TFT_CS   15
#define TFT_DC   2
#define TFT_RST  4

// 定義觸控晶片選擇接腳 (已拔掉 T_IRQ，所以只需傳入 CS)
#define TOUCH_CS 21

// 初始化物件
Adafruit_ILI9341 tft = Adafruit_ILI9341(TFT_CS, TFT_DC, TFT_RST);
XPT2046_Touchscreen ts(TOUCH_CS);

void setup() {
  Serial.begin(115200);
  
  // 初始化顯示器
  tft.begin();
  tft.setRotation(1); // 設定橫屏顯示
  tft.fillScreen(ILI9341_BLACK);
  
  // 初始化觸控
  ts.begin();
  ts.setRotation(1); // 觸控方向需與顯示方向配合

  // 顯示初始文字
  tft.setTextColor(ILI9341_WHITE);
  tft.setTextSize(2);
  tft.setCursor(10, 10);
  tft.print("ILI9341 Touch Ready");
  tft.setCursor(10, 40);
  tft.print("Please touch screen...");
}

void loop() {
  // 檢查是否有被觸控
  if (ts.touched()) {
    TS_Point p = ts.getPoint();
    
    // 過濾掉未觸碰時的極端值 (8191) 以及無效的低數值雜訊
    if (p.z > 200 && p.x < 4000 && p.y < 4000) {
      // 透過序列埠輸出 XYZ 座標與壓力值
      Serial.print("X = "); Serial.print(p.x);
      Serial.print("\tY = "); Serial.print(p.y);
      Serial.print("\tPressure (Z) = "); Serial.println(p.z);
      
      // 清除舊的數值顯示區域並印出新座標
      tft.fillRect(10, 80, 300, 150, ILI9341_BLACK);
      
      tft.setCursor(10, 80);
      tft.print("X Position: "); tft.print(p.x);
      
      tft.setCursor(10, 120);
      tft.print("Y Position: "); tft.print(p.y);
      
      tft.setCursor(10, 160);
      tft.print("Pressure (Z): "); tft.print(p.z);
    }
    
    delay(50); // 稍微延遲避免畫面刷新過快
  }
}
