#include <Arduino.h>
#include <Wire.h>

constexpr int kSda = 21;
constexpr int kClock = 22;

struct Button {
  const char* name;
  int pin;
  bool internalPullup;
};

constexpr Button kButtons[] = {
  {"START", 32, true},
  {"RESET", 33, true},
  {"M1 BREAK", 34, false},
  {"M2 BREAK", 35, false},
  {"M3 BREAK", 36, false},
};

void scanOled() {
  bool found = false;
  for (uint8_t address = 0x08; address <= 0x77; ++address) {
    Wire.beginTransmission(address);
    if (Wire.endTransmission() == 0) {
      Serial.printf("I2C device at 0x%02X\n", address);
      found = true;
    }
  }
  if (!found) {
    Serial.println("I2C: no device detected on GPIO21/GPIO22.");
  }
}

void setup() {
  Serial.begin(115200);
  for (const Button& button : kButtons) {
    pinMode(button.pin, button.internalPullup ? INPUT_PULLUP : INPUT);
  }
  Wire.begin(kSda, kClock);
  Wire.setTimeOut(10);
  delay(900);

  Serial.println("\nPANEL TEST. Send s to scan the OLED again.");
  Serial.println("Each button should read 1 released and 0 while held.");
  scanOled();
}

void loop() {
  if (Serial.available() && Serial.read() == 's') {
    scanOled();
  }
  for (const Button& button : kButtons) {
    Serial.printf("%s=%d  ", button.name, digitalRead(button.pin));
  }
  Serial.println();
  delay(700);
}
