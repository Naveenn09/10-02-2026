#include <SPI.h>
#include <SD.h>

#define SD_CS D2   // GPIO4

void setup() {
  Serial.begin(9600);
  delay(3000);

  Serial.println("SD BASIC TEST");
  SPI.begin();

  if (!SD.begin(SD_CS, SPI_HALF_SPEED)) {
    Serial.println("SD INIT FAILED");
    return;
  }

  Serial.println("SD INIT OK");

  if (SD.exists("test.txt")) {
    Serial.println("test.txt already exists");
  } else {
    Serial.println("Creating test.txt");
  }

  File f = SD.open("test.txt", FILE_WRITE);
  if (f) {
    f.println("Hello from ESP8266");
    f.close();
    Serial.println("Write OK");
  } else {
    Serial.println("File open FAILED");
  }
}

void loop() {}
