#include <SPI.h>
#include <SD.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ILI9341.h>

// -------- PINS --------
#define TFT_CS   D1
#define TFT_DC   D2
#define TFT_RST  D0

#define SD_CS    D4

Adafruit_ILI9341 tft(TFT_CS, TFT_DC, TFT_RST);

void setup() {
  Serial.begin(9600);
  delay(3000);

  SPI.begin();

  // ----- TFT INIT -----
  pinMode(TFT_CS, OUTPUT);
  digitalWrite(TFT_CS, HIGH);

  tft.begin();
  tft.setRotation(1);
  tft.fillScreen(ILI9341_BLACK);

  tft.setTextSize(2);
  tft.setTextColor(ILI9341_GREEN);
  tft.setCursor(10, 10);
  tft.println("Reading SD...");

  // ----- SD INIT -----
  pinMode(SD_CS, OUTPUT);
  digitalWrite(SD_CS, HIGH);

  if (!SD.begin(SD_CS)) {
    tft.setTextColor(ILI9341_RED);
    tft.println("SD INIT FAILED");
    return;
  }

  tft.setTextColor(ILI9341_YELLOW);
  tft.println("SD OK");

  // ----- READ FILE -----
  File file = SD.open("read.txt");
  if (!file) {
    tft.setTextColor(ILI9341_RED);
    tft.println("File open failed");
    return;
  }

  tft.fillScreen(ILI9341_BLACK);
  tft.setCursor(0, 0);
  tft.setTextColor(ILI9341_CYAN);
  tft.setTextSize(2);

  int y = 0;
  while (file.available()) {
    String line = file.readStringUntil('\n');
    tft.setCursor(0, y);
    tft.println(line);
    y += 20;

    if (y > 300) {   // prevent overflow
      break;
    }
  }

  file.close();
  Serial.println("File read & displayed");
}

void loop() {
}
