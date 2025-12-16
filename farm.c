#include <DHT.h>

#define DHTPIN 2
#define DHTTYPE DHT11

#define MQ2 A0
#define MQ135 A1
#define IR_PIN 3
#define TRIG 4
#define ECHO 5

DHT dht(DHTPIN, DHTTYPE);

void setup() {
  Serial.begin(9600);
  dht.begin();

  pinMode(MQ2, INPUT);
  pinMode(MQ135, INPUT);
  pinMode(IR_PIN, INPUT);
  pinMode(TRIG, OUTPUT);
  pinMode(ECHO, INPUT);

  Serial.println("Smart Poultry Farm System Started");
}

void loop() {
  // Temperature & Humidity
  float temp = dht.readTemperature();
  float hum = dht.readHumidity();

  // Gas Sensors
  int mq2Value = analogRead(MQ2);
  int mq135Value = analogRead(MQ135);

  // IR Sensor
  int irStatus = digitalRead(IR_PIN);

  // Ultrasonic Sensor
  digitalWrite(TRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG, LOW);
  long duration = pulseIn(ECHO, HIGH);
  int distance = duration * 0.034 / 2;

  Serial.println("---- Poultry Farm Data ----");
  Serial.print("Temperature: ");
  Serial.print(temp);
  Serial.println(" °C");

  Serial.print("Humidity: ");
  Serial.print(hum);
  Serial.println(" %");

  Serial.print("MQ-2 Gas Value: ");
  Serial.println(mq2Value);

  Serial.print("MQ-135 Air Quality: ");
  Serial.println(mq135Value);

  Serial.print("Feed Level Distance: ");
  Serial.print(distance);
  Serial.println(" cm");

  if (irStatus == HIGH) {
    Serial.println("Bird Movement Detected");
  }

  // Alert Condition
  if (temp > 35 || mq135Value > 400) {
    Serial.println("