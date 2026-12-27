// Smart Energy Meter with IoT Monitoring (ESP32)
// Measures mains voltage, current, real power and energy, shows them on a 16x2 I2C LCD
// and sends them to Blynk with GPS location and a magnet tamper flag.

#include "secrets.h"  // copy secrets.example.h to secrets.h first
#include "config.h"
#include "EnergyMath.h"

#define BLYNK_PRINT Serial
#include <WiFi.h>
#include <BlynkSimpleEsp32.h>
#include <LCD_I2C.h>
#include <Preferences.h>
#include <TinyGPS++.h>
#include <time.h>

// Blynk virtual pins
#define VPIN_VOLTAGE   V0
#define VPIN_POWER     V1
#define VPIN_ENERGY    V2
#define VPIN_TAMPER    V3
#define VPIN_LATITUDE  V4
#define VPIN_LONGITUDE V5
#define VPIN_TIME      V6

LCD_I2C lcd(LCD_ADDRESS, 16, 2);
TinyGPSPlus gps;
Preferences prefs;
PowerAccumulator accumulator;

Reading reading = {0, 0, 0, 0};
double energyTotal = 0;  // kWh
double energySaved = 0;  // value last written to flash
bool tamper = false;

uint32_t lastMeasure = 0;
uint32_t lastBlynk = 0;
uint32_t lastSave = 0;

void readGps() {
  while (Serial2.available()) gps.encode(Serial2.read());
}

// Samples both sensors together, so real power (not just V x I) can be calculated.
void measure() {
  accumulator.reset();
  uint32_t start = millis();
  while (millis() - start < SAMPLE_WINDOW_MS) {
    uint32_t v = analogReadMilliVolts(PIN_VOLTAGE);
    uint32_t i = analogReadMilliVolts(PIN_CURRENT);
    accumulator.add(v, i);
  }
  reading = accumulator.compute(VOLTAGE_CALIBRATION, CURRENT_DIVIDER / ACS712_SENSITIVITY,
                                MIN_VOLTS, MIN_AMPS);

  uint32_t now = millis();
  energyTotal += energyKwh(reading.power, now - lastMeasure);
  lastMeasure = now;
}

void printLine(int row, const char *text) {
  char line[17];
  snprintf(line, sizeof(line), "%-16s", text);  // pad, so old characters are cleared
  lcd.setCursor(0, row);
  lcd.print(line);
}

void updateLcd() {
  char text[32];
  snprintf(text, sizeof(text), "%.0fV %.2fA", reading.vrms, reading.irms);
  printLine(0, text);
  if (tamper) {
    printLine(1, "TAMPER DETECTED!");
  } else {
    snprintf(text, sizeof(text), "%.0fW %.2fkWh", reading.power, energyTotal);
    printLine(1, text);
  }
}

// Local date and time from GPS, or an empty string if there is no fix yet.
String localTime() {
  if (!gps.date.isValid() || !gps.time.isValid() || gps.date.year() < 2024) return "";
  struct tm t = {};
  t.tm_year = gps.date.year() - 1900;
  t.tm_mon = gps.date.month() - 1;
  t.tm_mday = gps.date.day();
  t.tm_hour = gps.time.hour();
  t.tm_min = gps.time.minute() + TIMEZONE_MINUTES;
  t.tm_sec = gps.time.second();
  mktime(&t);  // carries extra minutes over into hours and days
  char text[24];
  strftime(text, sizeof(text), "%d/%m/%Y %H:%M:%S", &t);
  return text;
}

void printSerial() {
  Serial.printf("V=%.1fV I=%.2fA P=%.0fW PF=%.2f E=%.4fkWh tamper=%d | pin: V=%.1fmV I=%.1fmV samples=%u\n",
                reading.vrms, reading.irms, reading.power, reading.powerFactor, energyTotal,
                tamper, accumulator.voltagePinMv(), accumulator.currentPinMv(),
                (unsigned)accumulator.count());
  if (accumulator.voltageClipped()) Serial.println("WARNING: voltage signal is clipping, see docs/calibration.md");
  if (accumulator.currentClipped()) Serial.println("WARNING: current signal is clipping, see docs/wiring.md");
}

void sendToBlynk() {
  Blynk.virtualWrite(VPIN_VOLTAGE, reading.vrms);
  Blynk.virtualWrite(VPIN_POWER, reading.power);
  Blynk.virtualWrite(VPIN_ENERGY, energyTotal);
  Blynk.virtualWrite(VPIN_TAMPER, tamper ? 1 : 0);
  if (gps.location.isValid()) {  // never send 0,0 before the first fix
    Blynk.virtualWrite(VPIN_LATITUDE, gps.location.lat());
    Blynk.virtualWrite(VPIN_LONGITUDE, gps.location.lng());
  }
  String now = localTime();
  if (now.length()) Blynk.virtualWrite(VPIN_TIME, now);
}

void setup() {
  Serial.begin(115200);
  pinMode(PIN_HALL, INPUT_PULLUP);
  analogSetPinAttenuation(PIN_CURRENT, ADC_11db);
  analogSetPinAttenuation(PIN_VOLTAGE, ADC_11db);

  lcd.begin(PIN_SDA, PIN_SCL);
  lcd.backlight();
  printLine(0, "Smart Energy");
  printLine(1, "Meter");

  Serial2.setRxBufferSize(1024);  // holds GPS data while the sensors are being sampled
  Serial2.begin(9600, SERIAL_8N1, PIN_GPS_RX, PIN_GPS_TX);

  prefs.begin("meter", false);
  energyTotal = energySaved = prefs.getDouble("kwh", 0);

  // Neither call waits, so the meter keeps working without internet.
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  Blynk.config(BLYNK_AUTH_TOKEN);

  lastMeasure = millis();
}

void loop() {
  readGps();
  if (WiFi.status() == WL_CONNECTED) Blynk.run();

  if (millis() - lastMeasure >= MEASURE_INTERVAL_MS) {
    measure();
    tamper = digitalRead(PIN_HALL) == LOW;
    updateLcd();
    printSerial();
  }

  if (Blynk.connected() && millis() - lastBlynk >= BLYNK_INTERVAL_MS) {
    lastBlynk = millis();
    sendToBlynk();
  }

  if (millis() - lastSave >= SAVE_INTERVAL_MS) {
    lastSave = millis();
    if (energyTotal != energySaved) {
      prefs.putDouble("kwh", energyTotal);
      energySaved = energyTotal;
    }
  }
}
