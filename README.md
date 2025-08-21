# Soil Quality Monitoring System

A professional IoT project that reads data from a 7-in-1 NPK soil sensor (via Modbus RS485) using an ESP8266 NodeMCU and sends the data to the Blynk cloud for real-time monitoring.

## Features
- Measures Soil Humidity, Temperature, Conductivity, and pH
- Measures Macronutrients: Nitrogen (N), Phosphorus (P), Potassium (K)
- WiFiManager for easy initial WiFi configuration
- Real-time dashboard on Blynk IoT platform

## Hardware Used
- ESP8266 NodeMCU
- JXCT 7-in-1 NPK Soil Sensor (RS485 Modbus)
- RS485 to TTL Converter Module

## Wiring Diagram
| NPK Sensor (RS485) | ESP8266 |
|---------------------|---------|
| A+                  |         |
| B-                  |         |
| VCC                 | 5V      |
| GND                 | GND     |

| RS485 Converter | ESP8266 |
|-----------------|---------|
| RO             | D6 (RX) |
| DI             | D5 (TX) |
| DE             | D3      |
| RE             | D4      |
| VCC            | 3.3V    |
| GND            | GND     |

## Blynk Setup
1. Create a new template in Blynk Cloud with the provided ID and Name.
2. Add 7 Data Streams (V0-V6) for each parameter.
3. Build a dashboard with gauges/charts for each stream.

## Libraries Used
- `BlynkSimpleEsp8266`
- `WiFiManager`
- `SoftwareSerial`
