#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <Servo.h>

// ---- OLED Setup ----
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET    -1
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

// ---- Servo Setup ----
Servo myServo;
#define SERVO_PIN 9   // Servo signal pin

int angle = 0;       // Current angle

void setup() {
  Serial.begin(9600);

  // Servo setup
  myServo.attach(SERVO_PIN);

  // OLED setup
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println(F("SSD1306 allocation failed"));
    for (;;);
  }

  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);
  display.setCursor(10, 20);
  display.println("Servo Ready...");
  display.display();
  delay(2000);

  Serial.println("Type angle between 0 and 180:");
}

void loop() {
  // Check if data is available in Serial Monitor
  if (Serial.available() > 0) {
    int inputAngle = Serial.parseInt(); // Read integer input

    if (inputAngle > 0 && inputAngle <= 180) {
      angle = inputAngle;
      myServo.write(angle);

      Serial.print("Moved to angle: ");
      Serial.println(angle);

      // ---- OLED Display ----
      display.clearDisplay();

      display.setTextSize(2);
      display.setCursor(5, 10);
      display.print("Angle:");
      display.print(angle);

      // Bar graph
      int barWidth = map(angle, 0, 180, 0, 128);
      display.fillRect(0, 50, barWidth, 10, SSD1306_WHITE);

      display.display();
    } else {
      Serial.println("");
    }
  }
}
