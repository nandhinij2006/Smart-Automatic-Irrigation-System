#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <DHT.h>

// Sensor pins
#define RAIN_PIN 2
#define SOIL_PIN A0
#define DHT_PIN 4

// Output pins
#define RELAY_PIN 7
#define BUZZER_PIN 8

// DHT settings
#define DHT_TYPE DHT11
DHT dht(DHT_PIN, DHT_TYPE);

// LCD settings
LiquidCrystal_I2C lcd(0x27, 16, 2);

// Soil moisture threshold
int dryThreshold = 600;

// Relay is active 
#define PUMP_ON LOW
#define PUMP_OFF HIGH

void setup() {

  Serial.begin(9600);

  pinMode(RAIN_PIN, INPUT);
  pinMode(RELAY_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);

  digitalWrite(RELAY_PIN, PUMP_OFF);
  digitalWrite(BUZZER_PIN, LOW);

  dht.begin();

  lcd.init();
  lcd.backlight();

  lcd.setCursor(0, 0);
  lcd.print("Smart Irrigation");
  lcd.setCursor(0, 1);
  lcd.print("System Starting");

  delay(2000);
  lcd.clear();
}

void loop() {

  // Read sensors
  int soilValue = analogRead(SOIL_PIN);

  // Most rain modules are active LOW
  int rainValue = digitalRead(RAIN_PIN);

  float temperature = dht.readTemperature();
  float humidity = dht.readHumidity();

  // Rain detection
  if (rainValue == LOW) {
    digitalWrite(BUZZER_PIN, HIGH);
    Serial.println("RAIN DETECTED");
  }
  else {
    digitalWrite(BUZZER_PIN, LOW);
    Serial.println("NO RAIN");
  }

  // Soil moisture control
  Serial.print("Soil Value: ");
  Serial.println(soilValue);

  if (soilValue > dryThreshold) {

    // Dry soil - Pump ON
    digitalWrite(RELAY_PIN, PUMP_ON);
    Serial.println("SOIL DRY - PUMP ON");

  }
  else {

    // Wet soil - Pump OFF
    digitalWrite(RELAY_PIN, PUMP_OFF);
    Serial.println("SOIL WET - PUMP OFF");

  }

  // Temperature and humidity
  if (isnan(temperature) || isnan(humidity)) {
    Serial.println("DHT11 ERROR");
  }
  else {
    Serial.print("Temperature: ");
    Serial.print(temperature);
    Serial.println(" C");

    Serial.print("Air Humidity: ");
    Serial.print(humidity);
    Serial.println(" %");
  }

  // LCD first row
  lcd.setCursor(0, 0);
  lcd.print("T:");

  if (isnan(temperature)) {
    lcd.print("--");
  }
  else {
    lcd.print(temperature, 1);
  }

  lcd.print("C H:");

  if (isnan(humidity)) {
    lcd.print("--");
  }
  else {
    lcd.print(humidity, 0);
  }

  lcd.print("% ");

  // LCD second row
  lcd.setCursor(0, 1);
  lcd.print("Soil:");

  int moisturePercent = map(soilValue, 1023, 0, 0, 100);
  moisturePercent = constrain(moisturePercent, 0, 100);

  lcd.print(moisturePercent);
  lcd.print("% ");

  if (soilValue > dryThreshold) {
    lcd.print("P:ON ");
  }
  else {
    lcd.print("P:OFF");
  }

  delay(2000);
}