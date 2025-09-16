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
#define SERVO_PIN 9   // Connect servo signal to D9

int angle = 0;       // Current angle
int step = 5;        // Step size for sweeping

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
  display.println("Servo Motor Ready...");
  display.display();
  delay(2000);
}

void loop() {
  // Move servo
  myServo.write(angle);

  // Serial debug
  Serial.print("Servo Angle: ");
  Serial.println(angle);

  // ---- OLED Display ----
  display.clearDisplay();

  display.setTextSize(2);
  display.setCursor(5, 10);
  display.print("Angle:");
  display.print(angle);


  // Bar graph for angle
  int barWidth = map(angle, 0, 180, 0, 128);
  display.fillRect(0, 50, barWidth, 10, SSD1306_WHITE);

  display.display();

  // Sweep logic
  angle += step;
  if (angle >= 180 || angle <= 0) step = -step;

  delay(200); // Adjust for speed
}
