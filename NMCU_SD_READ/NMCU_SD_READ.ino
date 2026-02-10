#include <SPI.h>
#include <SD.h>

#define SD_CS D2

void setup() {
  Serial.begin(9600);

  if (!SD.begin(SD_CS)) {
    Serial.println("SD init failed");
    return;
  }

  File dataFile = SD.open("log.txt");

  if (dataFile) {
    Serial.println("Reading log.txt:");
    while (dataFile.available()) {
      Serial.write(dataFile.read());
    }
    dataFile.close();
  }
}

void loop() {}
