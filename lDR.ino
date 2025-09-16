#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// ---- OLED Setup ----
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET    -1
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

// ---- LDR Setup ----
#define LDR_PIN A0  // Connect LDR + resistor as a voltage divider

void setup() {
  Serial.begin(9600);

  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println(F("SSD1306 allocation failed"));
    for (;;);
  }

  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);
  display.setCursor(0, 0);
  display.println("LDR Sensor Test");
  display.display();
  delay(1500);
}

void loop() {
  int ldrValue = analogRead(LDR_PIN);        // 0–1023
  int brightness = map(ldrValue, 0, 1023, 0, 100);  // Convert to 0–100 %

  // Serial debug
  Serial.print("LDR Value: ");
  Serial.print(ldrValue);
  Serial.print("   Brightness: ");
  Serial.print(brightness);
  Serial.println("%");

  // ---- OLED Display ----
  display.clearDisplay();

  // Title
  display.setTextSize(1);
  display.setCursor(0, 0);
  display.println("LDR Sensor Reading");

  // Show raw value
  display.setTextSize(2);
  display.setCursor(0, 15);
  display.print("Val: ");
  display.print(ldrValue);

  // Show percentage
  display.setTextSize(2);
  display.setCursor(0, 40);
  display.print(brightness);
  display.print("%");

  // Draw bar graph
  int barWidth = map(brightness, 0, 100, 0, 128);
  display.fillRect(0, 60, barWidth, 4, SSD1306_WHITE);

  display.display();
  delay(500);
}
