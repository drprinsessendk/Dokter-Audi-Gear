#include <SPI.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ST7789.h>

#define TFT_CS 10
#define TFT_DC 9
#define TFT_RST 8

Adafruit_ST7789 tft(TFT_CS, TFT_DC, TFT_RST);

void drawCentered(char c, uint8_t size, int16_t y, uint16_t color) {
  tft.setTextSize(size);
  tft.setTextColor(color);
  tft.setCursor((240 - 6 * size) / 2, y);
  tft.print(c);
}

void setup() {
  Serial.begin(9600);
  // Address the full controller and flip the panel so visible rows are 0..197.
  tft.init(240, 320);
  tft.setRotation(2);
  tft.fillScreen(ST77XX_BLACK);
}

void loop() {
  tft.fillScreen(ST77XX_RED);
  delay(800);
  tft.fillScreen(ST77XX_GREEN);
  delay(800);
  tft.fillScreen(ST77XX_BLUE);
  delay(800);
  tft.fillScreen(ST77XX_BLACK);
  tft.drawFastHLine(90, 12, 60, ST77XX_WHITE);
  tft.drawFastHLine(90, 185, 60, ST77XX_WHITE);
  tft.setTextSize(2);
  tft.setTextColor(ST77XX_WHITE);
  tft.setCursor(102, 24);
  tft.print(F("TOP"));
  tft.setCursor(102, 162);
  tft.print(F("BOT"));
  drawCentered('3', 10, 59, ST77XX_WHITE);
  delay(5000);
}
