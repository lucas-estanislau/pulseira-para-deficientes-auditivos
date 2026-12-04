#include <Arduino.h>
#include "vibracoes/reprodutor/reprodutor.h"

#define PINO_MOTOR 12
Reprodutor reprodutor(PINO_MOTOR);

unsigned long inicio = 0;
bool interrompido = false;

void setup() {
    Serial.begin(115200);

    pinMode(PINO_MOTOR, OUTPUT);
    analogWrite(PINO_MOTOR, 0);

    reprodutor.tocar(2);

    inicio = millis();
}

void loop() {
    reprodutor.atualizar();

    if (!interrompido && millis() - inicio >= 5000) {
        reprodutor.parar();
        interrompido = true;

        Serial.println("Vibracao interrompida!");
    }
}