#include <Adafruit_Sensor.h>
#include <DHT.h>
#include <DHT_U.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// ---- DHT11 Setup ----
#define DHTPIN 2        // Pin connected to DHT11
#define DHTTYPE DHT11   // DHT11 sensor type
DHT dht(DHTPIN, DHTTYPE);

// ---- OLED Setup ----
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1   // Reset pin (or -1 if sharing Arduino reset pin)
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

void setup() {
  Serial.begin(9600);
  dht.begin();

  // Initialize OLED
  if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) { // 0x3C is default I2C addr
    Serial.println(F("SSD1306 allocation failed"));
    for(;;);
  }
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 0);
  display.println("Kartis DHT11 Sensor Test");
  display.display();
  delay(500);
}

void loop() {
  float h = dht.readHumidity();
  float t = dht.readTemperature(); // Celsius
  float f = dht.readTemperature(true); // Fahrenheit

  // Check if any reads failed
  if (isnan(h) || isnan(t) || isnan(f)) {
    Serial.println(F("Failed to read from DHT sensor!"));
    return;
  }


  // Display on OLED
  display.clearDisplay();
  display.setTextSize(1);
  display.setCursor(30,0);
  display.print("Temperature");
  display.setCursor(26,15);
  display.setTextSize(2);
  display.print(t, 1);
  display.println(" C");

  display.setTextSize(1);
  display.setCursor(40,35);
  display.print("Humidity");
  display.setCursor(26,45);
  display.setTextSize(2);
  display.print(h, 1);
  display.println(" %");

  display.display();
  delay(2000); // Update every 2s
}
