#include <Arduino.h>
#include "vibracoes/reprodutor/reprodutor.h"

#define PINO_MOTOR 12
#define PINO_BOTAO 3
Reprodutor reprodutor(PINO_MOTOR);

volatile bool interrupcaoSolicitada = false;
bool interrompido = false;

void IRAM_ATTR solicitarParada() {
    interrupcaoSolicitada = true;
}

void setup() {
    Serial.begin(115200);

    pinMode(PINO_MOTOR, OUTPUT);
    pinMode(PINO_BOTAO, INPUT_PULLUP);
    analogWrite(PINO_MOTOR, 0);

    attachInterrupt(digitalPinToInterrupt(PINO_BOTAO), solicitarParada, FALLING);
    reprodutor.tocar(2);
}

void loop() {
    if (interrupcaoSolicitada && !interrompido) {
        reprodutor.parar();
        interrompido = true;

        Serial.println("Vibracao interrompida!");
    }

    reprodutor.atualizar();
}