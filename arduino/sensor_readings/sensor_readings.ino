#include <DHT.h>
#include <LiquidCrystal.h>

#define DHTPIN 2
#define DHTTYPE DHT22
#define MQ2_PIN A0

DHT dht(DHTPIN, DHTTYPE);

LiquidCrystal lcd(7, 8, 9, 10, 11, 12);

void setup() {
  Serial.begin(9600);
  dht.begin();

  lcd.begin(16, 2);
  lcd.print("Starting up...");
  delay(5000);
}

void loop() {
  //Reading DHT-22
  float temperature = dht.readTemperature();
  float humidity = dht.readHumidity();

  //reading MQ-2
  int gasValue = analogRead(MQ2_PIN);

  //Print values
  Serial.println("Temperature: ");
  Serial.println(temperature);
  Serial.println(" °C | Humidity: ");
  Serial.println(humidity);
  Serial.println(" % | MQ-2: ");
  Serial.println(gasValue);

  lcd.clear();

  lcd.setCursor(0, 0);
  lcd.print("T:");
  lcd.print(temperature);
  lcd.print("C H:");
  lcd.print(humidity);
  lcd.print("%");

  lcd.setCursor(0, 1);
  lcd.print("MQ-2: ");
  lcd.print(gasValue);

  delay(2000);
}
