#include <LiquidCrystal.h>

// LCD initialization: RS, E, D4, D5, D6, D7
LiquidCrystal lcd(12, 11, 5, 4, 3, 2);

// Analog input for the LM35 temperature sensor
const int tempSensorPin = A0;

void setup() {
  lcd.begin(16, 2);
  Serial.begin(9600);
  lcd.setCursor(0, 0);
}

void loop() {
  float temperature = readTemperature();

  Serial.print("Current Temperature: ");
  Serial.print(temperature);
  Serial.println(" C");

  lcd.setCursor(6, 0);
  lcd.print(temperature);
  lcd.print(" C ");

  delay(1000);
}

float readTemperature() {
  int sensorValue = analogRead(tempSensorPin);
  float voltage = (sensorValue / 1024.0) * 5000;
  float temperature = voltage / 10;

  return temperature;
}
