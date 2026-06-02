#include <UltrasonicSensor.h>

byte ledPins[] = {15, 2, 0, 4, 5, 18, 19, 21, 22, 23};
int ledCounts;

const int echoPin = 13;
const int trigPin = 14;

UltrasonicSensor ultrasonic(trigPin, echoPin);

int temperatura = 25;
int maxDistance = 50;
int minDistance = 2;

const int dangerDistance = 3;
const int warningDistance = 6;

unsigned long previousMillis = 0;
bool ledsState = false;

const int intervalSlow = 100;

const int pinBuzzer = 25;

void setup() {
  ledCounts = sizeof(ledPins) / sizeof(ledPins[0]);

  ultrasonic.setTemperature(temperatura);

  for (int i = 0; i < ledCounts; i++) {
    pinMode(ledPins[i], OUTPUT);
  }

  pinMode(pinBuzzer, OUTPUT);

  Serial.begin(115200);
}

float getSmoothedDistance() {
  float sum = 0;
  for (int i = 0; i < 5; i++) {
    sum += ultrasonic.distanceInCentimeters();
    delay(5);
  }
  return sum / 5.0;
}

void loop() {
  float distance = getSmoothedDistance();

  if (distance <= 0) return;

  if (distance < minDistance) distance = minDistance;
  if (distance > maxDistance) distance = maxDistance;

  unsigned long currentMillis = millis();

  if (distance <= dangerDistance) {
    setAllLeds(true);
    digitalWrite(pinBuzzer, HIGH);
  }

  else if (distance <= warningDistance) {
    if (currentMillis - previousMillis >= intervalSlow) {
      previousMillis = currentMillis;
      ledsState = !ledsState;

      setAllLeds(ledsState);
      digitalWrite(pinBuzzer, ledsState ? HIGH : LOW);
    }
  }

  else {
    digitalWrite(pinBuzzer, LOW);

    int ledsToTurnOn = map(distance, maxDistance, minDistance, 0, ledCounts);
    ledsToTurnOn = constrain(ledsToTurnOn, 0, ledCounts);

    for (int i = 0; i < ledCounts; i++) {
      digitalWrite(ledPins[i], i < ledsToTurnOn ? HIGH : LOW);
    }
  }

  Serial.print(distance);
  Serial.println(" cm");
}

void setAllLeds(bool state) {
  for (int i = 0; i < ledCounts; i++) {
    digitalWrite(ledPins[i], state ? HIGH : LOW);
  }
}