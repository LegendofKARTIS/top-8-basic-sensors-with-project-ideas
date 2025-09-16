#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// ---- OLED Setup ----
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET    -1
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

// ---- PIR Setup ----
#define PIR_PIN 2   // Connect PIR OUT pin to D2

void setup() {
  Serial.begin(9600);

  pinMode(PIR_PIN, INPUT);

  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println(F("SSD1306 allocation failed"));
    for (;;);
  }

  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(10, 20);
  display.println("PIR Sensor Ready...");
  display.display();
  delay(2000);
}

void loop() {
  int motion = digitalRead(PIR_PIN);

  display.clearDisplay();

  if (motion == HIGH) {
    Serial.println("Motion Detected!");

    display.setTextSize(2);
    display.setCursor(5, 10);
    display.println("MOTION");
    display.setCursor(5, 35);
    display.println("DETECTED");

    // Optional: Draw a warning box
    display.drawRect(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, SSD1306_WHITE);

  } else {
    Serial.println("No Motion");

    display.setTextSize(2);
    display.setCursor(15, 25);
    display.println("NO MOTION");
  }

  display.display();
  delay(500);
}
