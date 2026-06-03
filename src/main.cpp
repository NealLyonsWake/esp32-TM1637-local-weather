#include <Arduino.h>
#include <WiFI.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>
#include <TM1637Display.h>
#include <secrets.h>

// Weather API
const char* location = "Hampshire";

// Request URL
String endpoint = "https://api.weatherapi.com/v1/current.json?q=" + String(location) + "&key=" + String(API_KEY);

// TM1637 pins setup
#define CLK 19
#define DIO 18
TM1637Display display(CLK, DIO);

// Create the °C Symbol
const uint8_t Celsius[] = {
  SEG_A | SEG_B | SEG_F | SEG_G,  // Circle
  SEG_A | SEG_D | SEG_E | SEG_F   // C
};

// Create the °F Symbol
const uint8_t Fahrenheit[] = {
  SEG_A | SEG_B | SEG_F | SEG_G,  // Circle
  SEG_F | SEG_E | SEG_A | SEG_G   // F
};

// Globals for temperatures and timers
float current_temp_c = 9999; // Initial error value
float current_temp_f = 9999; // Initial error value
unsigned long last_fetch_time = 0;
const unsigned long fetch_interval = 3600000UL;  // 1 hour in milliseconds

// Init WiFi
void init_wifi() {
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  while (WiFi.status() != WL_CONNECTED) {
    delay(1000);
    Serial.println("Connecting to WiFi...");
  }
  Serial.println("Connection successful.");
}

// Request and update temperature
bool update_temperature() {
  HTTPClient http;
  http.begin(endpoint);

  int http_code = http.GET();

  if (http_code == HTTP_CODE_OK) { // Check for 200 code response
    String payload = http.getString();
    Serial.print(payload);

    // Parse JSON
    StaticJsonDocument<1024> doc;
    DeserializationError error = deserializeJson(doc, payload);

    if (error) {
      Serial.print("JSON parsing failed: ");
      Serial.println(error.c_str());
      http.end();
      return false;
    }

    // Get both temperature units
    current_temp_c = doc["current"]["temp_c"];
    current_temp_f = doc["current"]["temp_f"];
    http.end();
    return true;

  } else {
    Serial.print("Error during request: ");
    Serial.println(http_code);
    http.end();
    return false;
  }
}

void setup() {
  Serial.begin(115200);
  delay(1000);

  // Connect to WiFi 
  init_wifi();

  display.setBrightness(7);

  // Initial fetch request
  if (update_temperature()) {
    last_fetch_time = millis();
  }

}

void loop() {
  // Check if new data is due to be fetched
  if (millis() - last_fetch_time >= fetch_interval) {
    if (update_temperature()) {
      last_fetch_time = millis();
    } else {
      // Failed. Try again next loop
      Serial.println("Fetch failed, keeping old values.");
    }
  }

  // Show celsius
  Serial.print("Temp in celsius: ");
  Serial.println(current_temp_c, 2);

  // On the display
  int rounded_temp_c = round(current_temp_c);
  display.showNumberDec(rounded_temp_c, false, 2, 0);
  display.setSegments(Celsius, 2, 2);
  
  delay(5000);

    // Show fahrenheit
  Serial.print("Temp in fahrenheit: ");
  Serial.println(current_temp_f, 2);

  // On the display
  int rounded_temp_f = round(current_temp_f);
  display.showNumberDec(rounded_temp_f, false, 2, 0);
  display.setSegments(Fahrenheit, 2, 2);
  
  delay(5000);
}