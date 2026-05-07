#include <Arduino.h>

#include "DHT.h"
#include <SoftwareSerial.h>
 
#define DHT_PIN      9
#define FAN_PIN      7

#define HC05_RX      10
#define HC05_TX      11
 
#define SEND_INTERVAL 2000
 
DHT dht(DHT_PIN, DHT11);
SoftwareSerial BTSerial(HC05_RX, HC05_TX); // RX, TX
 
unsigned long lastSendTime = 0;
 
void setup() {
  Serial.begin(9600);
  BTSerial.begin(9600); // HC05 baudrate
 
  pinMode(FAN_PIN, OUTPUT);
  digitalWrite(FAN_PIN, LOW);
 
  Serial.println("ClimaSync Arduino iniciado");
  BTSerial.println("ClimaSync - Bluetooth conectado");
}
 
void loop() {
  // Recibir comandos de USB Serial
  if (Serial.available()) {
    char command = Serial.read();
    if (command == '1') {
      digitalWrite(FAN_PIN, HIGH);
      Serial.println("Ventilador: ON");
      BTSerial.println("Ventilador: ON");
    } else if (command == '0') {
      digitalWrite(FAN_PIN, LOW);
      Serial.println("Ventilador: OFF");
      BTSerial.println("Ventilador: OFF");
    }
  }

  // Recibir comandos de Bluetooth HC05
  if (BTSerial.available()) {
    char command = BTSerial.read();
    if (command == '1') {
      digitalWrite(FAN_PIN, HIGH);
      Serial.println("Ventilador: ON (BT)");
      BTSerial.println("Ventilador: ON");
    } else if (command == '0') {
      digitalWrite(FAN_PIN, LOW);
      Serial.println("Ventilador: OFF (BT)");
      BTSerial.println("Ventilador: OFF");
    }
  }
 
  unsigned long now = millis();
  if (now - lastSendTime >= SEND_INTERVAL) {
    lastSendTime = now;
 
    float temperature = dht.readTemperature();
    float humidity = dht.readHumidity();
 
    if (isnan(temperature) || isnan(humidity)) {
      Serial.println("Error reading DHT11 sensor!");
      BTSerial.println("Error reading DHT11 sensor!");
      return;
    }
 
    String data = "T:" + String(temperature) + ",H:" + String(humidity);
    Serial.println(data);
    BTSerial.println(data);
  }
}