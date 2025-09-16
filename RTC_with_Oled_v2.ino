#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include "RTClib.h"

// ---- OLED Setup ----
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET    -1
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

// ---- RTC Setup ----
RTC_DS3231 rtc;

// Short weekday names
const char* daysOfTheWeek[] = {"SUN","MON","TUE","WED","THU","FRI","SAT"};
const char* monthNames[] = {"JAN","FEB","MAR","APR","MAY","JUN","JUL","AUG","SEP","OCT","NOV","DEC"};

void setup() {
  Serial.begin(9600);

  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println(F("SSD1306 allocation failed"));
    for (;;);
  }

  if (!rtc.begin()) {
    Serial.println("Couldn't find RTC");
    while (1);
  }

  if (rtc.lostPower()) {
    Serial.println("RTC lost power, setting time!");
    rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));
  }

  display.clearDisplay();
  display.display();
}

void loop() {
  DateTime now = rtc.now();

  // Format full time HH:MM:SS
  char bufTime[9];
  sprintf(bufTime, "%02d:%02d:%02d", now.hour(), now.minute(), now.second());

  // Date format YYYY-MM-DD
  char bufDate[11];
  sprintf(bufDate, "%04d-%02d-%02d", now.year(), now.month(), now.day());

  // Day of week short
  const char* dayName = daysOfTheWeek[now.dayOfTheWeek()];

    // Date (day and month big)
  int dayNum = now.day();
  const char* monthName = monthNames[now.month() - 1];
  int yearNum = now.year();
  // Serial Monitor output
  Serial.print("Time: ");
  Serial.print(bufTime);
  Serial.print("  Date: ");
  Serial.println(bufDate);
  // ---- OLED Display ----
  display.clearDisplay();

  // Big Techy Time
  display.setTextSize(2);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(18, 5);
  display.print(bufTime);

  // Divider line
  display.drawLine(0, 25, SCREEN_WIDTH, 25, SSD1306_WHITE);

  // year
  display.setTextSize(1);
  display.setCursor(5, 35);
  display.print(yearNum);
  // month
  display.setTextSize(2);
  display.setCursor(5, 45);
  display.print(monthName);
  // date
  display.setTextSize(3);
  display.setCursor(43, 38);
  display.print(dayNum);

  // Vertical divider
  display.drawLine(85, 25, 85, 64, SSD1306_WHITE);

  // Day right side
  display.setTextSize(2);
  display.setCursor(90, 40);
  display.print(dayName);

  display.display();
  delay(1000);
}
