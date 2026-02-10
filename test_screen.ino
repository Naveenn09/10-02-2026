#include <SPI.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ST7735.h>

#define TFT_CS   D8
#define TFT_DC   D4
#define TFT_RST  D3

Adafruit_ST7735 tft = Adafruit_ST7735(TFT_CS, TFT_DC, TFT_RST);

void setup() {
  tft.initR(INITR_BLACKTAB);  // if blank, try BLACKTAB or GREENTAB
  tft.fillScreen(ST77XX_BLACK);
}

void loop() {}
