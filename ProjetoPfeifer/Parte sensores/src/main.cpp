#include <Arduino.h>
#include "sensores/campainha.h"
#include "sensores/gas.h"
#include "mqtt/mqtt.h"

Campainha campainha(18); // Create an instance of Campainha on pin 18
Gas gas(19); // Create an instance of Gas on pin 19
Mqtt mqtt("Wokwi-GUEST", "", "test.mosquitto.org", 1883); // Create an instance of Mqtt

void setup()
{
  Serial.begin(115200);

  campainha.iniciar(); // Initialize the campainha
  gas.iniciar(); // Initialize the gas sensor
  mqtt.iniciar(); // Initialize the MQTT client
}

void loop() {
    mqtt.atualizar();

    if (campainha.detectar()) {
        Serial.println("Campainha pressionada!");
        mqtt.publicar("pfeifer/casa/eventos", "1");
    }

    if (gas.detectar()) {
        Serial.println("Alerta! Gas detectado!");
        mqtt.publicar("pfeifer/casa/eventos", "2");
    }
}