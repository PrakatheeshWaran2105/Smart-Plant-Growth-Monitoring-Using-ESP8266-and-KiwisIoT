# Smart Plant Growth Monitoring Using ESP8266 and KiwisIoT

An IoT-based smart plant monitoring system using ESP8266 NodeMCU, soil moisture probe, DHT11 sensor, LDR module, HC-SR04 ultrasonic sensor, and KiwisIoT cloud dashboard to monitor plant growing conditions remotely.

# smart-plant-growth-monitoring-using-esp8266-and-kiwisiot

**Description:** An IoT-based plant growth monitoring system using ESP8266 NodeMCU and multiple sensors to monitor soil moisture, temperature, humidity, light conditions, and estimated plant growth through the KiwisIoT cloud dashboard.

# Smart Plant Growth Monitoring Using ESP8266 and KiwisIoT

## About

The Smart Plant Growth Monitoring System is designed to monitor important environmental conditions required for healthy plant growth using ESP8266 NodeMCU and multiple sensors.

The system uses a two-wire soil moisture probe to monitor soil moisture, a DHT11 sensor to measure temperature and humidity, an LDR module to detect light conditions, and an HC-SR04 ultrasonic sensor to estimate plant growth.

The ESP8266 collects sensor readings and processes the information. The data can be transmitted to the KiwisIoT cloud dashboard through Wi-Fi for remote monitoring.

Users can monitor soil moisture, temperature, humidity, light status, plant distance, and estimated plant growth from the dashboard.

## Features

- Real-time soil moisture monitoring
- Temperature monitoring
- Humidity monitoring
- Light condition detection
- Ultrasonic distance measurement
- Estimated plant growth calculation
- Wi-Fi-based cloud communication
- KiwisIoT dashboard integration
- Remote plant condition monitoring

## Hardware Components

| **Component** | **Quantity** |
|---|---:|
| ESP8266 NodeMCU | 1 |
| Two-Pin Soil Moisture Probe | 1 |
| DHT11 Temperature and Humidity Sensor | 1 |
| LDR Sensor Module | 1 |
| HC-SR04 Ultrasonic Sensor | 1 |
| 10kΩ Resistor | 1 |
| 1kΩ Resistor | 1 |
| 2kΩ Resistor | 1 |
| Breadboard | 1 |
| Jumper Wires | As required |
| USB Cable / 5V USB Supply | 1 |
| Plant Pot | 1 |

## Software Requirements

- Arduino IDE
- ESP8266 Board Package
- DHT Sensor Library
- Adafruit Unified Sensor Library
- KiwisIoT Arduino Library (for the corresponding cloud integration)
- KiwisIoT Account
- Wi-Fi Connection

## Circuit Connections

### Soil Moisture Probe

The two-wire soil moisture probe is connected using a resistor-divider arrangement.

| **Connection** | **ESP8266 / Circuit** |
|---|---|
| 3.3V | 10kΩ resistor input |
| 10kΩ resistor output | A0 |
| Soil probe wire 1 | A0 node |
| Soil probe wire 2 | GND |

**Note:** Calibrate the dry and wet soil readings to calculate the moisture percentage accurately. Check the maximum A0 input voltage supported by your particular NodeMCU board before connecting the circuit.

### DHT11 Sensor

| **DHT11** | **ESP8266 NodeMCU** |
|---|---|
| VCC | 3.3V |
| DATA | D4 |
| GND | GND |

### LDR Sensor Module

| **LDR Module** | **ESP8266 NodeMCU** |
|---|---|
| VCC | 3.3V |
| DO | D5 |
| GND | GND |

The digital output detects bright and dark conditions. It does not provide an accurate lux measurement.

### HC-SR04 Ultrasonic Sensor

| **HC-SR04** | **ESP8266 NodeMCU** |
|---|---|
| VCC | VIN (5V) |
| GND | GND |
| TRIG | D6 |
| ECHO | D7 through voltage divider |

**ECHO Voltage Divider:**

- HC-SR04 ECHO → 1kΩ resistor → D7 input node
- D7 input node → 2kΩ resistor → GND

**Safety:** The HC-SR04 ECHO output may be 5V. Use a voltage divider or logic-level shifter before connecting it to the ESP8266 GPIO. Never connect the 5V ECHO signal directly to the ESP8266.

## Working Principle

1. The soil moisture probe detects changes in soil moisture.
2. The DHT11 sensor measures surrounding temperature and humidity.
3. The LDR module detects bright and dark conditions.
4. The HC-SR04 ultrasonic sensor measures the distance between the sensor and the plant.
5. The ESP8266 processes the collected sensor readings.
6. Plant growth is estimated by comparing the initial sensor-to-soil distance with the current sensor-to-plant distance.
7. The sensor information can be sent to KiwisIoT through Wi-Fi for remote monitoring.

### Plant Growth Calculation

The ultrasonic sensor is mounted above the plant and pointed downward.

**Plant Growth (cm) = Initial Distance (cm) − Current Distance (cm)**

The initial distance is measured from the sensor to the soil surface. The current distance is measured from the sensor to the top of the plant.

This provides an estimated plant height and may vary due to leaf movement and sensor positioning.

## KiwisIoT Dashboard Configuration

Create a dashboard on KiwisIoT and configure the following channels:

| **Channel ID** | **Parameter** | **Unit** |
|---|---|---|
| 0 | Soil Moisture | % |
| 1 | Temperature | °C |
| 2 | Humidity | % |
| 3 | Light Status | 0 = Dark, 1 = Bright |
| 4 | Plant Distance | cm |
| 5 | Plant Growth | cm |

The channel IDs configured in the dashboard must match the channel IDs used in the program and the actual KiwisIoT device integration.

## Configuration

Before uploading the program, update:

- Wi-Fi SSID
- Wi-Fi Password
- Soil dry calibration value
- Soil wet calibration value
- Initial sensor-to-soil distance
- DHT sensor type
- KiwisIoT Dashboard ID and device credentials, if required by your integration

Install the ESP8266 board package and required sensor libraries in Arduino IDE.

Select **NodeMCU 1.0 (ESP-12E Module)**, choose the correct COM port, and upload the program.

Open the Serial Monitor to verify the sensor readings.

**Security:** Do not upload your actual Wi-Fi password, API tokens, or private device credentials to a public repository. Use placeholders in the example code.

## Applications

- Smart home gardening
- Indoor plant monitoring
- Greenhouse monitoring
- Nursery management
- Smart agriculture
- Educational IoT projects
- Plant growth observation

## Future Improvements

- Automatic plant watering using a relay and water pump
- Low soil moisture notifications
- Temperature and humidity alerts
- Historical plant growth tracking
- Multiple plant monitoring
- Solar-powered monitoring system
- AI-based plant health analysis

## Project Links:https://www.hackster.io/prakatheesh2105/smart-plant-growth-monitoring-using-esp8266-and-kiwisiot-0fc1b1

**KiwisIoT Platform:** https://www.kiwisiot.com/

**Learn More:** https://kiwisiot.in/

**GitHub Repository:** https://github.com/Kiwistron/KiwisIoT-Projects
