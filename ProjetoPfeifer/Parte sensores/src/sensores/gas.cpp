#include "gas.h"

Gas::Gas(int pino) {
    this->pino = pino;
}

void Gas::iniciar() {
    pinMode(pino, INPUT);
    estadoAnterior = (digitalRead(pino) == LOW);
}

bool Gas::detectar() {
    bool estadoAtual = digitalRead(pino) == LOW;
    bool acionamento = estadoAtual && !estadoAnterior;

    estadoAnterior = estadoAtual;

    return acionamento;
}