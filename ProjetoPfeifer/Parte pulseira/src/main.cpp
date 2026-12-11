#include <Arduino.h>
#include "vibracoes/reprodutor/reprodutor.h"
#include "mqtt/mqtt.h"

#define PINO_MOTOR 12
#define PINO_BOTAO 14

Reprodutor reprodutor(PINO_MOTOR);
Mqtt mqtt(reprodutor);

volatile bool botaoAcionado = false;

bool verificandoBotao = false;
unsigned long tempoAcionamento = 0;

const unsigned long tempoDebounce = 50;

// Interrupção do botão
void IRAM_ATTR solicitarParada() {
    botaoAcionado = true;
}

void verificarBotao() {

    if (botaoAcionado) {
        botaoAcionado = false;

        if (!verificandoBotao) {
            verificandoBotao = true;
            tempoAcionamento = millis();
        }
    }

    if (verificandoBotao) {

        // Cancela se o botão voltar ao estado HIGH
        if (digitalRead(PINO_BOTAO) == HIGH) {
            verificandoBotao = false;
            return;
        }

        // Confirma se permaneceu pressionado por 50 ms
        if (millis() - tempoAcionamento >= tempoDebounce) {

            verificandoBotao = false;

            Serial.println("Botao pressionado e validado!");

            reprodutor.solicitarParada();
        }
    }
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

    mqtt.atualizar();

    verificarBotao();

    reprodutor.atualizar();
}