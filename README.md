 Project Description

The Smart Energy Meter with IoT Monitoring is an advanced system that measures electrical energy consumption and uploads the data to the cloud in real-time.

It enables users to:

Monitor electricity usage remotely
Analyze energy consumption patterns
Reduce power wastage
 Objectives
Real-time energy monitoring
Remote access via IoT
Improve energy efficiency
Enable smart billing system
 Features

 Real-time energy consumption tracking
 Voltage, Current & Power measurement
 Wi-Fi based data transmission
 Cloud dashboard visualization
 Overload detection alerts
 Historical data analysis

 Tech Stack
Category	Technology Used
Microcontroller	ESP32 / Arduino
Programming	Embedded C / C++
Sensors	ACS712, Voltage Sensor (ZMPT101B)
IoT Platform	ThingSpeak / Blynk
Communication	Wi-Fi
🛠️ Hardware Components
ESP32 / Arduino Board
ACS712 Current Sensor
ZMPT101B Voltage Sensor
Energy Meter Module (optional)
LCD / OLED Display
Relay Module (for load control)
Breadboard & Jumper Wires
 System Architecture
[ Voltage & Current Sensors ] → [ ESP32 ] → [ Wi-Fi ] → [ Cloud ] → [ User Dashboard ]
 Working
Voltage and current sensors measure electrical parameters
ESP32 calculates power and energy consumption
Data is transmitted via Wi-Fi
Cloud platform stores and visualizes the data
User monitors usage through dashboard
🔌 Circuit Connections
ACS712        → Analog Pin (GPIO34)
ZMPT101B      → Analog Pin (GPIO35)
Relay Module  → GPIO5
LCD/OLED      → I2C (SDA, SCL)
 Getting Started
 Install Libraries
WiFi Library (ESP32)
ThingSpeak / Blynk Library
LiquidCrystal / Adafruit Display Library
 Configure Wi-Fi
const char* ssid = "YOUR_WIFI";
const char* password = "YOUR_PASSWORD";
 Upload Code
Select board: ESP32 Dev Module
Upload using Arduino IDE
 Output
Real-time voltage, current, and power readings
Cloud-based dashboard graphs
Energy usage trends
 Screenshots
 Hardware Setup

(Add image here)

Dashboard Output

(Add screenshot here)

Applications
Smart homes
Industrial energy monitoring
Smart billing systems
Energy auditing
 Limitations
Requires stable internet connection
Sensor calibration needed for accuracy
Not utility-grade certified
 Future Scope
 Mobile App integration
 AI-based energy prediction
 Smart prepaid billing system
⚡ Integration with smart grid
