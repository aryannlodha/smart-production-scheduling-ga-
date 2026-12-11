#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

constexpr uint8_t kOledAddress = 0x3C;
Adafruit_SSD1306 display(128, 64, &Wire, -1, 100000, 100000);

void setup() {
  Serial.begin(115200);
  delay(800);
  Wire.begin(21, 22, 100000);

  Wire.beginTransmission(kOledAddress);
  if (Wire.endTransmission() != 0) {
    Serial.println("No I2C response at 0x3C.");
    return;
  }

  Serial.println("I2C response at 0x3C.");
  if (!display.begin(SSD1306_SWITCHCAPVCC, kOledAddress, false, false)) {
    Serial.println("Could not initialize the SSD1306 library.");
    return;
  }

  display.clearDisplay();
  display.display();
  display.ssd1306_command(SSD1306_DISPLAYON);
  Serial.println("Watch for three white flashes.");
  for (int flash = 0; flash < 3; ++flash) {
    display.ssd1306_command(SSD1306_DISPLAYALLON);
    delay(400);
    display.ssd1306_command(SSD1306_DISPLAYALLON_RESUME);
    delay(600);
  }

  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(2);
  display.setCursor(0, 0);
  display.println("OLED OK");
  display.display();
  Serial.println("Flash test done. The screen should now say OLED OK.");
}

void loop() {}
