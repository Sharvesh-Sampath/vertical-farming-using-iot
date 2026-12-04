#include <WiFi.h>
#include <ArduinoIoTCloud.h>
#include <Arduino_ConnectionHandler.h>
#include <LiquidCrystal_I2C.h>
#include <DHT.h>

// Define pin connections
#define DHT_PIN 13             // Pin for temperature & humidity sensor
#define SOIL_MOISTURE_PIN 34   // Analog pin for soil moisture sensor
#define WATER_LEVEL_PIN 35     // Analog pin for water level sensor
#define PUMP_PIN 26            // Pin for water pump relay
#define LIGHT_PIN 27           // Pin for LED grow light

// Define thresholds
const int MOISTURE_THRESHOLD = 30;   // Moisture level threshold to trigger the pump
const int WATER_LOW_THRESHOLD = 300; // Low water level threshold (analog value)

// Adjust these values for the pump and growing setup.
const unsigned long PUMP_RUN_MS = 5000;
const unsigned long PUMP_REST_MS = 60000;
const unsigned long PUMP_SENSOR_INTERVAL_MS = 100;
const unsigned long DISPLAY_INTERVAL_MS = 2000;

// DHT sensor setup
#define DHTTYPE DHT22          // DHT 22 (AM2302) sensor
DHT dht(DHT_PIN, DHTTYPE);

// LCD setup
LiquidCrystal_I2C lcd(0x27, 16, 2);

// WiFi and Arduino Cloud variables
const char WIFI_SSID[] = "your_wifi_ssid";
const char WIFI_PASSWORD[] = "your_wifi_password";

String thing_id = "your_thing_id";  // Replace with your Thing ID
String device_id = "your_device_id"; // Replace with your Device ID

// Cloud variables
float temperature;
float humidity;
int soilMoisture;
int waterLevel;
bool pumpState = false;
bool lightState = false;

unsigned long pumpChangedAt = 0;
bool pumpHasRun = false;

void readSensors();
void controlPump(unsigned long now);
void controlLight();
void displayLCD();

void setup() {
  // Initialize serial, LCD, DHT sensor
  Serial.begin(115200);
  lcd.begin();
  lcd.backlight();
  dht.begin();

  // Initialize pump and light pins
  pinMode(PUMP_PIN, OUTPUT);
  pinMode(LIGHT_PIN, OUTPUT);
  digitalWrite(PUMP_PIN, LOW);
  digitalWrite(LIGHT_PIN, LOW);
  
  // Connect to WiFi and Arduino IoT Cloud
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  while (WiFi.status() != WL_CONNECTED) {
    delay(1000);
    Serial.println("Connecting to WiFi...");
  }
  Serial.println("Connected to WiFi");

  ArduinoCloud.begin(thing_id, device_id, WIFI_SSID, WIFI_PASSWORD);
}

void loop() {
  const unsigned long now = millis();
  static unsigned long lastPumpSample = now - PUMP_SENSOR_INTERVAL_MS;
  static unsigned long lastDisplayUpdate = now - DISPLAY_INTERVAL_MS;

  if (now - lastPumpSample >= PUMP_SENSOR_INTERVAL_MS) {
    lastPumpSample = now;
    soilMoisture = analogRead(SOIL_MOISTURE_PIN);
    waterLevel = analogRead(WATER_LEVEL_PIN);
  }
  controlPump(now);

  ArduinoCloud.update();
  controlLight();

  if (now - lastDisplayUpdate >= DISPLAY_INTERVAL_MS) {
    lastDisplayUpdate = now;
    readSensors();
    displayLCD();
  }
}

// Function to read sensor data
void readSensors() {
  temperature = dht.readTemperature();
  humidity = dht.readHumidity();
  
  // Debug prints
  Serial.print("Temperature: "); Serial.println(temperature);
  Serial.print("Humidity: "); Serial.println(humidity);
  Serial.print("Soil Moisture: "); Serial.println(soilMoisture);
  Serial.print("Water Level: "); Serial.println(waterLevel);
}

// Function to control water pump
void controlPump(unsigned long now) {
  const bool needsWater = soilMoisture < MOISTURE_THRESHOLD;
  const bool hasWater = waterLevel > WATER_LOW_THRESHOLD;
  const unsigned long elapsed = now - pumpChangedAt;

  if (pumpState) {
    if (!hasWater || !needsWater || elapsed >= PUMP_RUN_MS) {
      digitalWrite(PUMP_PIN, LOW);
      pumpState = false;
      pumpChangedAt = now;
    }
  } else if (needsWater && hasWater && (!pumpHasRun || elapsed >= PUMP_REST_MS)) {
    digitalWrite(PUMP_PIN, HIGH);
    pumpState = true;
    pumpHasRun = true;
    pumpChangedAt = now;
  }
}

// Function to control LED light
void controlLight() {
  if (lightState) {
    digitalWrite(LIGHT_PIN, HIGH);  // Turn on light
  } else {
    digitalWrite(LIGHT_PIN, LOW);   // Turn off light
  }
}

// Function to display data on LCD
void displayLCD() {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Temp: ");
  lcd.print(temperature);
  lcd.print("C");
  
  lcd.setCursor(0, 1);
  lcd.print("Soil: ");
  lcd.print(soilMoisture);
  lcd.print(" ");
  lcd.print("Pump:");
  lcd.print(pumpState ? "ON" : "OFF");
}
