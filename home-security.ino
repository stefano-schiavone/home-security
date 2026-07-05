#include <LiquidCrystal.h>

// Pin definitions
const int lcdRS = 7;
const int lcdE = 6;
const int lcdD4 = 5;
const int lcdD5 = 4;
const int lcdD6 = 3;
const int lcdD7 = 2;

const int tempSensorPin = A0;  // NTC thermistor
const int lightSensorPin = A1; // Photoresistor
const int tiltSensorPin = 12;  // Tilt switch
const int buzzerPin = 13;      // Buzzer

// Thresholds
const int LIGHT_THRESHOLD = 20; // Above this means someone turned on the light
const float TEMP_THRESHOLD =
    49.0; // Temperature threshold for checking for fire

LiquidCrystal lcd(lcdRS, lcdE, lcdD4, lcdD5, lcdD6, lcdD7);

void setup() {
  lcd.begin(16, 2);
  lcd.clear();

  pinMode(tempSensorPin, INPUT);
  pinMode(lightSensorPin, INPUT);
  pinMode(tiltSensorPin, INPUT);
  pinMode(buzzerPin, OUTPUT);

  Serial.begin(9600);
}

void loop() {
  // Read all sensors
  int tiltState = digitalRead(tiltSensorPin);
  int lightLevel = analogRead(lightSensorPin);

  // Temperature
  float raw = analogRead(tempSensorPin);
  float voltage = raw * 5.0 / 1023.0;
  float resistance = (voltage / 5.0) * 10000.0 / (1.0 - (voltage / 5.0));
  float temperature =
      1.0 / ((1.0 / 298.15) + (1.0 / 3950.0) * log(resistance / 10000.0));
  temperature = temperature - 273.15; // Convert to Celsius

  // Buzzer control
  bool alarm = (tiltState == HIGH) || (lightLevel > LIGHT_THRESHOLD);
  digitalWrite(buzzerPin, alarm ? HIGH : LOW);

  // Serial debug
  Serial.print("Light: ");
  Serial.println(lightLevel);
  Serial.print("Temperature: ");
  Serial.print(temperature);
  Serial.println(" °C");

  // LCD update (every 1.5s)
  static unsigned long lastUpdate = 0;
  static float previousTemperature = 0.0; // Store last displayed value

  if (millis() - lastUpdate >= 1500) {
    lcd.clear(); // Clear only when we refresh

    if (temperature > TEMP_THRESHOLD) {
      if (temperature < previousTemperature) {
        lcd.print("COOLING: ");
      } else {
        lcd.print("HOT: ");
      }
      lcd.print(temperature);
      lcd.print(" C");
    } else {
      // Temperature below threshold
      lcd.print("NORMAL");
    }

    previousTemperature = temperature;
    lastUpdate = millis();
  }
}
