#define BLYNK_PRINT Serial
#define BLYNK_TEMPLATE_ID "TMPL3pkg0rHqp"
#define BLYNK_TEMPLATE_NAME "Smart Plant Monitoring"

#include <WiFi.h>
#include <WiFiClient.h>
#include <BlynkSimpleEsp32.h>
#include "DHT.h"

// ====== BLYNK CONFIG ======
char auth[] = "hxfVss4wkhhv1e_IAKaQ0MX2dla1Treu";
char ssid[] = "SAMEER MD iPhone";
char pass[] = "8712304799";

// ====== PINS ======
#define DHTPIN 14
#define DHTTYPE DHT11
#define SOIL_PIN 34
#define RELAY_PIN 26
#define WATER_LEVEL_PIN 35 // Optional

// ====== DATA STREAMS ======
#define V_HUMIDITY V0      // Humidity
#define V_MANUAL_SWITCH V1 // Manual pump control
#define V_SOIL V2          // Soil Moisture
#define V_TEMP V3          // Temperature
#define V_WATER_LEVEL V4   // Water Level

DHT dht(DHTPIN, DHTTYPE);
BlynkTimer timer;

// Soil moisture threshold (%)
int soilThreshold = 40;

// Pump timing (ms)
unsigned long basePumpTime = 10000; // 10 seconds base
unsigned long pumpTime; 
unsigned long pumpStartTime = 0;
bool pumpRunning = false;
bool manualOverride = false;

// ----- Manual Control via Blynk -----
BLYNK_WRITE(V_MANUAL_SWITCH) {
  int value = param.asInt();
  if(value == 1) {
    manualOverride = true;
    digitalWrite(RELAY_PIN, LOW); // Pump ON
    Blynk.virtualWrite(V_MANUAL_SWITCH, 1);
  } else {
    manualOverride = false;
    digitalWrite(RELAY_PIN, HIGH); // Pump OFF
    Blynk.virtualWrite(V_MANUAL_SWITCH, 0);
  }
}

// ----- Pump Control based on soil & DHT -----
void controlPump(int soilPercent, float temperature, float humidity, int waterLevelRaw) {
  if(manualOverride) return; // Skip auto if manual ON

  // Safety check: prevent pump running if water level too low
  if(waterLevelRaw < 200) { // Adjust threshold based on sensor
    digitalWrite(RELAY_PIN, HIGH);
    pumpRunning = false;
    Blynk.virtualWrite(V_MANUAL_SWITCH, 0);
    Serial.println("Water level too low! Pump OFF");
    return;
  }

  // Calculate pump time based on temperature & humidity
  if (temperature > 30 && humidity < 40) {
    pumpTime = basePumpTime * 3; // 30 sec
  } else if (temperature > 25 && humidity < 50) {
    pumpTime = basePumpTime * 2; // 20 sec
  } else {
    pumpTime = basePumpTime; // 10 sec
  }

  // Start pump if soil is dry and not already running
  if (soilPercent < soilThreshold && !pumpRunning) {
    digitalWrite(RELAY_PIN, LOW); // Pump ON
    pumpStartTime = millis();
    pumpRunning = true;
    Blynk.virtualWrite(V_MANUAL_SWITCH, 1);
  }

  // Stop pump after pumpTime
  if (pumpRunning && millis() - pumpStartTime >= pumpTime) {
    digitalWrite(RELAY_PIN, HIGH); // Pump OFF
    pumpRunning = false;
    Blynk.virtualWrite(V_MANUAL_SWITCH, 0);
  }
}

// ----- Send Sensor Data -----
void sendSensorData() {
  float temperature = dht.readTemperature();
  float humidity = dht.readHumidity();

  if(isnan(temperature) || isnan(humidity)) {
    Serial.println("Failed to read DHT sensor!");
    return;
  }

  int soilRaw = analogRead(SOIL_PIN);
  int soilPercent = map(soilRaw, 4095, 0, 0, 100);

  int waterLevelRaw = analogRead(WATER_LEVEL_PIN);

  // Send data to Blynk
  Blynk.virtualWrite(V_HUMIDITY, humidity);
  Blynk.virtualWrite(V_TEMP, temperature);
  Blynk.virtualWrite(V_SOIL, soilPercent);
  Blynk.virtualWrite(V_WATER_LEVEL, waterLevelRaw);

  // Automatic pump control
  controlPump(soilPercent, temperature, humidity, waterLevelRaw);

  // Debug
  Serial.print("Temp: "); Serial.print(temperature);
  Serial.print(" °C, Humidity: "); Serial.print(humidity);
  Serial.print("%, Soil: "); Serial.print(soilPercent);
  Serial.print("%, PumpRunning: "); Serial.println(pumpRunning);
}

void setup() {
  Serial.begin(115200);
  dht.begin();
  pinMode(RELAY_PIN, OUTPUT);
  digitalWrite(RELAY_PIN, HIGH); // Pump OFF initially

  Blynk.begin(auth, ssid, pass);
  timer.setInterval(2000L, sendSensorData); // every 2 sec
}

void loop() {
  Blynk.run();
  timer.run();
}
