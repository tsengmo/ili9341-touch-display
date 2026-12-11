#include <SPI.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ILI9341.h>
#include <XPT2046_Touchscreen.h>

// 接腳定義
#define TFT_CS   15
#define TFT_DC   2
#define TFT_RST  4
#define TOUCH_CS 21

Adafruit_ILI9341 tft = Adafruit_ILI9341(TFT_CS, TFT_DC, TFT_RST);
XPT2046_Touchscreen ts(TOUCH_CS);

// 25個練習字的名稱（用於序列埠或狀態記錄）
const char* kanjiNames[] = {
  "Yong (永)", "Yi (一)", "Er (二)", "San (三)", "Shi (十)", 
  "Ren (人)", "Da (大)", "Xiao (小)", "Shan (山)", "Shui (水)", 
  "Huo (火)", "Mu (木)", "Ri (日)", "Yue (月)", "Tian (田)", 
  "Zhong (中)", "Kou (口)", "Shou (手)", "Xin (心)", "Tian (天)", 
  "Shang (上)", "Xia (下)", "Zuo (左)", "You (右)", "Men (門)"
};
const int totalKanji = 25;
int currentIndex = 0;
int strokeCount = 0;

const int screenWidth = 240;
const int screenHeight = 320;

bool isDrawing = false;

void setup() {
  Serial.begin(115200);
  
  tft.begin();
  tft.setRotation(0); // 直式畫面
  tft.fillScreen(ILI9341_BLACK);
  
  ts.begin();
  ts.setRotation(0);

  drawUI();
}

void loop() {
  if (ts.touched()) {
    TS_Point p = ts.getPoint();
    
    // 過濾無效雜訊
    if (p.z > 200 && p.x < 4000 && p.y < 4000) {
      int touchX = map(p.x, 200, 3800, 0, screenWidth);
      int touchY = map(p.y, 200, 3800, 0, screenHeight);
      
      // 檢查是否點擊下方按鈕區域 (Y > 260)
      if (touchY > 260) {
        handleButtonPress(touchX);
        delay(200);
      } 
      // 檢查是否在中央手寫區
      else if (touchY > 60 && touchY < 250 && touchX > 10 && touchX < 230) {
        if (!isDrawing) {
          isDrawing = true;
          strokeCount++;
          updateHeader();
        }
        tft.fillCircle(touchX, touchY, 3, ILI9341_WHITE);
      }
    }
  } else {
    isDrawing = false;
  }
}

// 繪製完整介面
void drawUI() {
  tft.fillScreen(ILI9341_BLACK);
  
  // 1. 頂部狀態列背景
  tft.fillRect(0, 0, screenWidth, 40, ILI9341_NAVY);
  tft.setTextColor(ILI9341_WHITE);
  tft.setTextSize(2);
  
  // 顯示進度
  tft.setCursor(10, 12);
  tft.print(currentIndex + 1);
  tft.print("/");
  tft.print(totalKanji);
  
  // 顯示筆畫
  tft.setCursor(120, 12);
  tft.print("Strokes:");
  tft.print(strokeCount);

  // 2. 中央手寫格框線
  tft.drawRect(10, 50, 220, 200, ILI9341_BLUE);
  tft.drawFastHLine(10, 150, 220, ILI9341_DARKGREY); 
  tft.drawFastVLine(120, 50, 200, ILI9341_DARKGREY);

  // 3. 顯示目前字體名稱 (用英文拼音代替以防亂碼)
  tft.setTextColor(ILI9341_DARKGREY);
  tft.setTextSize(2);
  tft.setCursor(30, 135);
  tft.print(kanjiNames[currentIndex]);

  // 4. 下方按鈕區 (Clear, Template, Prev, Next)
  int btnY = 270;
  int btnH = 40;
  int btnW = 55;
  
  // 按鈕 1: Clear (清除)
  tft.fillRect(5, btnY, btnW, btnH, ILI9341_DARKGREY);
  tft.drawRect(5, btnY, btnW, btnH, ILI9341_WHITE);
  tft.setTextColor(ILI9341_WHITE);
  tft.setTextSize(1);
  tft.setCursor(15, btnY + 15);
  tft.print("CLEAR");

  // 按鈕 2: Mode (範本)
  tft.fillRect(65, btnY, btnW, btnH, ILI9341_DARKGREY);
  tft.drawRect(65, btnY, btnW, btnH, ILI9341_WHITE);
  tft.setCursor(75, btnY + 15);
  tft.print("MODE");

  // 按鈕 3: Prev (上一字)
  tft.fillRect(125, btnY, btnW, btnH, ILI9341_DARKGREY);
  tft.drawRect(125, btnY, btnW, btnH, ILI9341_WHITE);
  tft.setCursor(138, btnY + 15);
  tft.print("PREV");

  // 按鈕 4: Next (下一字)
  tft.fillRect(185, btnY, btnW, btnH, ILI9341_DARKGREY);
  tft.drawRect(185, btnY, btnW, btnH, ILI9341_WHITE);
  tft.setCursor(198, btnY + 15);
  tft.print("NEXT");
}

// 更新頂部筆畫數
void updateHeader() {
  tft.fillRect(120, 0, 120, 40, ILI9341_NAVY);
  tft.setTextColor(ILI9341_WHITE);
  tft.setTextSize(2);
  tft.setCursor(120, 12);
  tft.print("Strokes:");
  tft.print(strokeCount);
}

// 處理下方按鈕點擊事件
void handleButtonPress(int x) {
  if (x >= 5 && x < 60) {
    // 點擊 CLEAR
    strokeCount = 0;
    drawUI();
  } 
  else if (x >= 65 && x < 120) {
    // 點擊 MODE
    drawUI();
  } 
  else if (x >= 125 && x < 180) {
    // 點擊 PREV (上一字)
    if (currentIndex > 0) {
      currentIndex--;
    } else {
      currentIndex = totalKanji - 1;
    }
    strokeCount = 0;
    drawUI();
  } 
  else if (x >= 185 && x <= 240) {
    // 點擊 NEXT (下一字)
    if (currentIndex < totalKanji - 1) {
      currentIndex++;
    } else {
      currentIndex = 0;
    }
    strokeCount = 0;
    drawUI();
  }
}
