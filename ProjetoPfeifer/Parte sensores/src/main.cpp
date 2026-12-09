#include <Arduino.h>
#include "sensores/campainha.h"
#include "sensores/gas.h"
#include "mqtt/mqtt.h"

Campainha campainha(18);
Gas gas(27);
Mqtt mqtt;


void setup() {
    Serial.begin(115200);

    campainha.iniciar();
    gas.iniciar();
    mqtt.iniciar();
}

void loop() {
    mqtt.atualizar();

    if (campainha.detectar()) {
        Serial.println("Campainha pressionada!");
        mqtt.publicar("pfeifer/casa/eventos", "0");
    }

    if (gas.detectar()) {
        Serial.println("Alerta! Gas detectado!");
        mqtt.publicar("pfeifer/casa/eventos", "1");
    }
}