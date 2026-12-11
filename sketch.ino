#include <Arduino.h>
#include <DHTesp.h>
#include <math.h>

DHTesp dht;

const int doorPin = 18;
const int ledPin = 23;
const int buzzerPin = 19;

unsigned long openTime = 0;
bool wasOpen = false;

void setup() {
  Serial.begin(115200);
  pinMode(doorPin, INPUT_PULLUP);
  pinMode(ledPin, OUTPUT);
  pinMode(buzzerPin, OUTPUT);
  dht.setup(15, DHTesp::DHT22);
}

void loop() {
  bool doorOpen = digitalRead(doorPin) == HIGH;
  unsigned long now = millis();

  if (doorOpen && !wasOpen) {
    openTime = now;
  }

  unsigned long seconds = doorOpen ? (now - openTime) / 1000 : 0;

  TempAndHumidity data = dht.getTempAndHumidity();

  bool error = isnan(data.temperature) || isnan(data.humidity);
  bool doorAlarm = doorOpen && seconds >= 30;
  bool tempAlarm = !error && data.temperature > 8;
  bool alarm = doorAlarm || tempAlarm || error;

  digitalWrite(ledPin, alarm ? HIGH : LOW);

  if (alarm) {
    tone(buzzerPin, 1000);
  } else {
    noTone(buzzerPin);
  }

  Serial.println("----------------");

  if (error) {
    Serial.println("Sensor ERROR");
  } else {
    Serial.print("Temperature: ");
    Serial.println(data.temperature);
    Serial.print("Humidity: ");
    Serial.println(data.humidity);
  }

  Serial.print("Door: ");
  Serial.println(doorOpen ? "OPEN" : "CLOSED");

  Serial.print("Open duration: ");
  Serial.println(seconds);

  Serial.print("Alarm: ");
  Serial.println(alarm ? "ACTIVE" : "NORMAL");

  if (doorAlarm) Serial.println("DOOR LEFT OPEN!");
  if (tempAlarm) Serial.println("HIGH TEMPERATURE!");
  if (error) Serial.println("DHT22 ERROR!");

  wasOpen = doorOpen;
  delay(1000);
}