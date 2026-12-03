#include <Arduino.h>
#include "vibracoes/reprodutor/reprodutor.h"

Reprodutor reprodutor;

unsigned long inicio = 0;
bool interrompido = false;

void setup() {
    Serial.begin(115200);

    pinMode(PINO_MOTOR, OUTPUT);
    analogWrite(PINO_MOTOR, 0);

    // Inicia o padrão campainha (índice 0)
    reprodutor.tocar(0);
}

void loop() {
    reprodutor.atualizar();
    if (!interrompido && millis() - inicio >= 5000) {
        reprodutor.parar();
        interrompido = true;

        Serial.println("Vibracao interrompida!");
    }
}