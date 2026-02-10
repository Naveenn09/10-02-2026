#include <SPI.h>
#include <SD.h>

#define SD_CS D2  

void setup() {
  Serial.begin(9600);

  Serial.println("ESP STARTED");
  Serial.println("Initializing SD card...");

  SPI.begin();  

  if (!SD.begin(SD_CS)) {
    Serial.println("SD card initialization failed!");
    return;
  }

  Serial.println("SD card initialized.");

  File dataFile = SD.open("log.txt", FILE_WRITE);

  if (dataFile) {
    dataFile.println("NodeMCU SD Card Log");
    dataFile.println("Testing SD card Module");
    dataFile.println("--------------------");
    dataFile.close();
    Serial.println("Data written to SD card.");
  } else {
    Serial.println("Error opening file.");
  }
}

void loop() {
  }
