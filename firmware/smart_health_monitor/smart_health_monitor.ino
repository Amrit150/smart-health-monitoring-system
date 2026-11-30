#include <OneWire.h>
#include <DallasTemperature.h>
#include <Wire.h>
#include <MAX30100.h>
#include <WiFi.h>
#include <HTTPClient.h>

// DS18B20 Setup
#define ONE_WIRE_BUS 15
OneWire oneWire(ONE_WIRE_BUS);
DallasTemperature tempSensor(&oneWire);

// MAX30100 Setup
MAX30100 pulseOximeter;

// Variables
float temperature;
uint16_t irValue = 0;
uint16_t redValue = 0;
int ecgValue, pulseValue;

// ThingSpeak API
const char* server = "http://api.thingspeak.com/update";
String apiKey = "YOUR_THINGSPEAK_WRITE_API_KEY";

// WiFi Credentials
const char* ssid = "YOUR_WIFI_SSID";
const char* password = "YOUR_WIFI_PASSWORD";

void setup() {
  Serial.begin(115200);

  // Connect to WiFi
  WiFi.begin(ssid, password);
  Serial.println("Connecting to WiFi...");

  unsigned long startAttemptTime = millis();

  // Wait for WiFi connection with 10 seconds timeout
  while (WiFi.status() != WL_CONNECTED && millis() - startAttemptTime < 10000) {
    delay(500);
    Serial.print(".");
  }

  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("\nWiFi connected!");
  } else {
    Serial.println("\nFailed to connect to WiFi. Check SSID/Password or Router settings.");
  }

  // Initialize DS18B20
  tempSensor.begin();
  Serial.println("DS18B20 initialized");

  // Initialize MAX30100
  Wire.begin(21, 22); // SDA = 21, SCL = 22
  if (pulseOximeter.begin()) {
    Serial.println("MAX30100 initialized successfully");
  } else {
    Serial.println("MAX30100 initialization failed!");
  }
}

void readTemperature() {
  tempSensor.requestTemperatures();
  temperature = tempSensor.getTempCByIndex(0);
  Serial.print("Temperature: ");
  Serial.println(temperature);
}

void readPulseOximeter() {
  pulseOximeter.update(); // Updates the sensor readings
  pulseOximeter.getRawValues(&irValue, &redValue);

  Serial.print("IR Value: ");
  Serial.println(irValue);
  Serial.print("Red LED Value: ");
  Serial.println(redValue);
}

void readECGandPulse() {
  ecgValue = analogRead(34);  // Read AD8232 on GPIO34
  pulseValue = analogRead(35); // Read HW827 on GPIO35
  Serial.print("ECG Value: ");
  Serial.println(ecgValue);
  Serial.print("Pulse Value: ");
  Serial.println(pulseValue);
}

void sendToThingSpeak() {
  if (WiFi.status() == WL_CONNECTED) {
    HTTPClient http;
    String url = String(server) + "?api_key=" + apiKey +
                 "&field1=" + String(temperature) +
                 "&field2=" + String(ecgValue) +
                 "&field3=" + String(pulseValue) +
                 "&field4=" + String(irValue) +
                 "&field5=" + String(redValue);

    http.begin(url);
    int httpCode = http.GET();

    if (httpCode > 0) {
      Serial.println("Data sent to ThingSpeak successfully!");
    } else {
      Serial.print("Error sending data. HTTP code: ");
      Serial.println(httpCode);
    }
    http.end();
  } else {
    Serial.println("WiFi not connected. Cannot send data.");
  }
}

void loop() {
  Serial.println("\nReading Data...");

  readTemperature();
  delay(500);

  readPulseOximeter();
  delay(500);

  readECGandPulse();
  delay(500);

  sendToThingSpeak();
  delay(15000); // Wait 15 seconds before next upload
}
