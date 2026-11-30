# Smart Health Monitoring System

An **ESP32-based IoT health monitoring system** that acquires real-time vital signs—body temperature, heart rate/SpO₂ optical signals, ECG, and analog pulse—and streams them over Wi-Fi to a **ThingSpeak** cloud dashboard for remote visualization.

| Hardware Prototype | ThingSpeak ECG Output |
|---|---|
| ![Hardware Prototype](images/prototype.jpeg) | ![ThingSpeak Output](images/thingspeak_output.jpeg) |

## System Flowchart

![System Flowchart](images/flowchart.jpeg)

## Sensors & Pin Mapping

| Sensor | Parameter | Interface / ESP32 Pin | ThingSpeak Field |
|---|---|---|---|
| `DS18B20` | Body Temperature (°C) | 1-Wire (`GPIO 15`) | `field1` |
| `AD8232` | ECG Signal | Analog (`GPIO 34`) | `field2` |
| `HW-827` | Analog Pulse Signal | Analog (`GPIO 35`) | `field3` |
| `MAX30100` | IR & Red LED (SpO₂ / Heart Rate) | I2C (`SDA: 21`, `SCL: 22`) | `field4` (IR), `field5` (Red) |

## Setup & Usage

1. Open [firmware/smart_health_monitor/smart_health_monitor.ino](firmware/smart_health_monitor/smart_health_monitor.ino) in Arduino IDE (with ESP32 board support installed).
2. Install the required libraries via Library Manager:
   - `OneWire`
   - `DallasTemperature`
   - `MAX30100`
3. Replace the placeholder credentials in `smart_health_monitor.ino`:
   ```cpp
   String apiKey = "YOUR_THINGSPEAK_WRITE_API_KEY";
   const char* ssid = "YOUR_WIFI_SSID";
   const char* password = "YOUR_WIFI_PASSWORD";
   ```
4. Upload to the ESP32 and open the Serial Monitor (`115200` baud) to verify sensor readings and ThingSpeak HTTP uploads every 15 seconds.

## Team

- Amrit Kaur Rooprai
- Ch. Neha Singha
- Nandita Goyal
- Sumit Singh
