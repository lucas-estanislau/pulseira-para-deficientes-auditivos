#include <Arduino.h>
#include "sensores/campainha.h"
#include "sensores/gas.h"
#include "sensores/ultrassonico.h"

#include "mqtt/mqtt.h"

Campainha campainha(18);
Gas gas(27);
Ultrassonico ultrassonico(27, 26); 
Mqtt mqtt;


void setup() {
    Serial.begin(115200);

    campainha.iniciar();
    gas.iniciar();
    ultrassonico.iniciar();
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

    ultrassonico.atualizar();

    if (ultrassonico.temNovaMedicao()) {
        if(ultrassonico.obterPorcentagemProximidade() != ""){
            Serial.print("Alerta! Ultrassonico enviado! Tipo de proximidade: ");
            Serial.println(ultrassonico.obterPorcentagemProximidade());
            mqtt.publicar("pfeifer/casa/eventos", ultrassonico.enviarPorcentagemProximidade());
        }
    }
}