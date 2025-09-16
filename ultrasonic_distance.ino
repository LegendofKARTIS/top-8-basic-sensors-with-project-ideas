#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET    -1
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

// Pins
#define TRIG_PIN 9
#define ECHO_PIN 8
#define BUZZER_PIN 11

void setup() {
  Serial.begin(9600);

  // OLED init
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println(F("SSD1306 allocation failed"));
    for (;;);
  }
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 0);
  display.println(F("Ultrasonic Radar"));
  display.display();

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  digitalWrite(BUZZER_PIN, LOW);
}

void loop() {
  // Trigger ultrasonic pulse
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  // Measure echo
  long duration = pulseIn(ECHO_PIN, HIGH);
  int distance = duration * 0.034 / 2; // in cm

  // Clamp values
  if (distance <= 0 || distance > 200) distance = 200; // limit to 200cm max

  // Serial output
  Serial.print("Distance: ");
  Serial.print(distance);
  Serial.println(" cm");

  // OLED Display
  display.clearDisplay();

  // Title
  display.setTextSize(1);
  display.setCursor(20, 0);
  display.println("DISTANCE SENSOR");

  // Large Distance Value
  display.setTextSize(3);
  display.setCursor(20, 20);
  display.print(distance);
  display.println(" cm");

  // Progress bar (fills as object is closer)
  int barWidth = map(distance, 0, 100, 120, 0); // closer = longer bar
  display.drawRect(4, 50, 120, 10, SSD1306_WHITE); // border
  display.fillRect(4, 50, barWidth, 10, SSD1306_WHITE);

  // Warning text if too close
  if (distance < 10) {
    display.setTextSize(1);
    display.setCursor(10, 10);
    display.println("WARNING! Too close");
    tone(BUZZER_PIN, 1000, 200);
  } else {
    noTone(BUZZER_PIN);
  }

  display.display();
  delay(200);
}
