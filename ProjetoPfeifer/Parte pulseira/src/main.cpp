
#include <Arduino.h>
#include "vibracoes/reprodutor/reprodutor.h"
#include "mqtt/mqtt.h" 

#define PINO_MOTOR 12
#define PINO_BOTAO 14

Reprodutor reprodutor(PINO_MOTOR);
Mqtt mqtt(reprodutor);

// Interrupção do botão
void IRAM_ATTR solicitarParada() {
    reprodutor.solicitarParada();
}

void setup() {
    Serial.begin(115200);

    pinMode(PINO_MOTOR, OUTPUT);
    pinMode(PINO_BOTAO, INPUT_PULLUP);

    analogWrite(PINO_MOTOR, 0);

    attachInterrupt(
        digitalPinToInterrupt(PINO_BOTAO),
        solicitarParada,
        FALLING
    );

    Serial.println("Inicializando sistema...");

    mqtt.iniciar();

    Serial.println("Sistema inicializado!");
}

void loop() {
    // Mantém a conexão Wi-Fi e MQTT
    mqtt.atualizar();

    // Atualiza a reprodução das vibrações
    reprodutor.atualizar();
}
