#include <Arduino.h>
#include <WiFi.h>
#include <AntaresESPHTTP.h>
#include <Adafruit_SSD1306.h>
#include <Wire.h>
#include <ArduinoJson.h>

#define ACCESSKEY "6d2037ca7598fc08:53aa9b2181782f19"
#define applicationName "smart-home-sajidan"
#define deviceControl "home-control"
#define WIFISSID "sajidan"
#define PASSWORD "satuduatigas"

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
#define OLED_SDA 21
#define OLED_SCL 22

AntaresESPHTTP antares(ACCESSKEY);
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

void setup() {
  Serial.begin(115200);
  Wire.begin(OLED_SDA, OLED_SCL);

  if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("SSD1306 allocation failed");
    while(true);
  }

  display.clearDisplay();
  display.setTextSize(2);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0,20);
  display.println("Connecting...");
  display.display();

  if (antares.wifiConnection(WIFISSID, PASSWORD)) {
      display.clearDisplay();
      display.setCursor(0,20);
      display.println("WiFi Connected");
      display.display();
  } else {
      display.clearDisplay();
      display.setCursor(0,20);
      display.println("WiFi Failed");
      display.display();
  }
}

void loop() {
  antares.get(applicationName, deviceControl);
  String raw = antares.getRaw(applicationName, deviceControl);
  Serial.println("[RAW] " + raw);

  if(raw.length() > 0){
    DynamicJsonDocument doc(256);
    DeserializationError error = deserializeJson(doc, raw);

    if(!error){
      String text = doc["oled_text"];
      if(text.length() > 0){
        display.clearDisplay();
        display.setCursor(0,20);
        display.println(text);
        display.display();
        Serial.println("[OLED] Text received: " + text);
      }
    } else {
      Serial.println("[ERROR] JSON parsing failed");
    }
  }

  delay(1000);
}
