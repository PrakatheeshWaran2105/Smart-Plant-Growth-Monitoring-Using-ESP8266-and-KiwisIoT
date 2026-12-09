
#include <ESP8266WiFi.h>
#include <DHT.h>

// =====================================
// WIFI CONFIGURATION
// =====================================

const char* WIFI_SSID = "YOUR_WIFI_NAME";
const char* WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";

// =====================================
// KIWISIOT CONFIGURATION
// =====================================

const char* DASHBOARD_ID = "dash_1791381337342";

// Add your actual API URL and device token
// when you have the KiwisIoT integration details.

// =====================================
// SENSOR PIN CONFIGURATION
// =====================================

#define SOIL_PIN A0

#define DHT_PIN D4
#define DHT_TYPE DHT11

#define LDR_PIN D5

#define TRIG_PIN D6
#define ECHO_PIN D7

// =====================================
// DHT SENSOR OBJECT
// =====================================

DHT dht(DHT_PIN, DHT_TYPE);

// =====================================
// SOIL CALIBRATION
// =====================================

// Replace with your actual dry and wet readings
const int SOIL_DRY = 850;
const int SOIL_WET = 400;

// =====================================
// PLANT GROWTH CONFIGURATION
// =====================================

// Initial distance from ultrasonic sensor
// to the soil surface (in cm)
const float BASELINE_DISTANCE_CM = 30.0;

// Change to LOW if your LDR module
// outputs LOW when bright.
const int LDR_BRIGHT_LEVEL = HIGH;

// =====================================
// SENSOR VARIABLES
// =====================================

int soilRaw = 0;
int soilMoisture = 0;

float temperature = NAN;
float humidity = NAN;

int lightRaw = 0;
String lightStatus = "Unknown";

float plantDistance = NAN;
float plantGrowth = NAN;

// =====================================
// WIFI CONNECTION
// =====================================

void connectWiFi() {

  if (WiFi.status() == WL_CONNECTED) {
    return;
  }

  Serial.println();
  Serial.print("Connecting to WiFi: ");
  Serial.println(WIFI_SSID);

  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  int attempts = 0;

  while (WiFi.status() != WL_CONNECTED && attempts < 30) {

    delay(500);
    Serial.print(".");

    attempts++;
  }

  Serial.println();

  if (WiFi.status() == WL_CONNECTED) {

    Serial.println("WiFi Connected!");

    Serial.print("IP Address: ");
    Serial.println(WiFi.localIP());

  } else {

    Serial.println("WiFi Connection Failed!");
  }
}

// =====================================
// SOIL MOISTURE READING
// =====================================

int readSoilMoisture() {

  long total = 0;

  for (int i = 0; i < 10; i++) {

    total += analogRead(SOIL_PIN);
    delay(10);
  }

  soilRaw = total / 10;

  int percentage = map(
    soilRaw,
    SOIL_DRY,
    SOIL_WET,
    0,
    100
  );

  percentage = constrain(percentage, 0, 100);

  return percentage;
}

// =====================================
// ULTRASONIC DISTANCE
// =====================================

float readPlantDistance() {

  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(3);

  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);

  digitalWrite(TRIG_PIN, LOW);

  unsigned long duration = pulseIn(
    ECHO_PIN,
    HIGH,
    30000
  );

  if (duration == 0) {
    return NAN;
  }

  float distance = duration * 0.0343 / 2.0;

  if (distance < 2 || distance > 400) {
    return NAN;
  }

  return distance;
}

// =====================================
// READ ALL SENSORS
// =====================================

void readAllSensors() {

  // Soil moisture
  soilMoisture = readSoilMoisture();

  // Temperature and humidity
  temperature = dht.readTemperature();
  humidity = dht.readHumidity();

  // Light detection
  lightRaw = digitalRead(LDR_PIN);

  if (lightRaw == LDR_BRIGHT_LEVEL) {
    lightStatus = "Bright";
  } else {
    lightStatus = "Dark";
  }

  // Plant distance
  plantDistance = readPlantDistance();

  // Plant growth estimation
  if (!isnan(plantDistance)) {

    plantGrowth =
      BASELINE_DISTANCE_CM - plantDistance;

    if (plantGrowth < 0) {
      plantGrowth = 0;
    }

  } else {

    plantGrowth = NAN;
  }
}

// =====================================
// JSON FLOAT HELPER
// =====================================

void printJSONFloat(float value, int decimals) {

  if (isnan(value)) {
    Serial.print("null");
  } else {
    Serial.print(value, decimals);
  }
}

// =====================================
// KIWISIOT JSON OUTPUT
// =====================================

void printJSONData() {

  Serial.println();
  Serial.println("KIWISIOT JSON DATA:");

  Serial.print("{");

  Serial.print("\"dashboard_id\":\"");
  Serial.print(DASHBOARD_ID);
  Serial.print("\"");

  Serial.print(",\"device\":\"ESP8266\"");

  Serial.print(",\"project\":");
  Serial.print("\"Smart Plant Growth Monitoring\"");

  Serial.print(",\"soil_raw\":");
  Serial.print(soilRaw);

  Serial.print(",\"soil_moisture\":");
  Serial.print(soilMoisture);

  Serial.print(",\"temperature\":");
  printJSONFloat(temperature, 1);

  Serial.print(",\"humidity\":");
  printJSONFloat(humidity, 1);

  Serial.print(",\"light_raw\":");
  Serial.print(lightRaw);

  Serial.print(",\"light_status\":\"");
  Serial.print(lightStatus);
  Serial.print("\"");

  Serial.print(",\"plant_distance_cm\":");
  printJSONFloat(plantDistance, 1);

  Serial.print(",\"plant_growth_cm\":");
  printJSONFloat(plantGrowth, 1);

  Serial.println("}");
}

// =====================================
// PRINT SENSOR DATA
// =====================================

void printPlantMonitorData() {

  Serial.println();
  Serial.println("======================================");
  Serial.println("    SMART PLANT GROWTH MONITORING");
  Serial.println("======================================");

  Serial.print("Dashboard ID     : ");
  Serial.println(DASHBOARD_ID);

  Serial.print("WiFi Status      : ");

  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("Connected");
  } else {
    Serial.println("Disconnected");
  }

  Serial.print("Soil Raw         : ");
  Serial.println(soilRaw);

  Serial.print("Soil Moisture    : ");
  Serial.print(soilMoisture);
  Serial.println("%");

  Serial.print("Temperature      : ");

  if (isnan(temperature)) {
    Serial.println("DHT Reading Failed");
  } else {
    Serial.print(temperature, 1);
    Serial.println(" C");
  }

  Serial.print("Humidity         : ");

  if (isnan(humidity)) {
    Serial.println("DHT Reading Failed");
  } else {
    Serial.print(humidity, 1);
    Serial.println("%");
  }

  Serial.print("Light Status     : ");
  Serial.println(lightStatus);

  Serial.print("Plant Distance   : ");

  if (isnan(plantDistance)) {
    Serial.println("Unavailable");
  } else {
    Serial.print(plantDistance, 1);
    Serial.println(" cm");
  }

  Serial.print("Plant Growth     : ");

  if (isnan(plantGrowth)) {
    Serial.println("Unavailable");
  } else {
    Serial.print(plantGrowth, 1);
    Serial.println(" cm");
  }

  Serial.println("======================================");

  printJSONData();

  Serial.println();
}

// =====================================
// SETUP
// =====================================

void setup() {

  Serial.begin(115200);

  delay(1000);

  Serial.println();
  Serial.println("SMART PLANT GROWTH MONITOR");
  Serial.println("Initializing ESP8266...");

  // Sensor pins
  pinMode(LDR_PIN, INPUT);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  digitalWrite(TRIG_PIN, LOW);

  // Initialize DHT
  dht.begin();

  delay(2000);

  // Connect WiFi
  connectWiFi();

  Serial.println();
  Serial.println("All sensors initialized!");
  Serial.println("Monitoring started...");
}

// =====================================
// MAIN LOOP
// =====================================

void loop() {

  // Maintain WiFi connection
  if (WiFi.status() != WL_CONNECTED) {

    Serial.println("WiFi disconnected!");
    connectWiFi();
  }

  // Read all sensors
  readAllSensors();

  // Display readings and JSON
  printPlantMonitorData();

  // Update every 5 seconds
  delay(5000);
}
