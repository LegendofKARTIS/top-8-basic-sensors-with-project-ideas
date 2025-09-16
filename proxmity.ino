#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET    -1
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

// Pins
#define IR_SENSOR_PIN 2   // IR sensor digital output connected to D2
#define BUZZER_PIN 11      // Buzzer connected to D8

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
  display.println(F("IR Sensor + OLED + Buzzer"));
  display.display();
  delay(1500);

  pinMode(IR_SENSOR_PIN, INPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  digitalWrite(BUZZER_PIN, LOW);
}

void loop() {
  int sensorValue = digitalRead(IR_SENSOR_PIN);

  display.clearDisplay();
  display.setTextSize(2);
  display.setCursor(5, 20);

  if (sensorValue == LOW) { // LOW means object detected (depends on sensor module)
    Serial.println("Object Detected");
    display.println("Object!");
    display.display();
    noTone(BUZZER_PIN);

    
  } else {
    Serial.println("No Object");
    display.println("No Object");
    display.display();

    tone(BUZZER_PIN, 1000, 200); // 1kHz beep for 200ms
  }

  delay(200);
}
