#include "campainha.h"

Campainha::Campainha(int pino) {
    this->pino = pino;
}

void Campainha::iniciar() {
    pinMode(pino, INPUT_PULLUP);

    estadoAnterior = digitalRead(pino) == LOW;
    ultimaLeitura = estadoAnterior;
    tempoUltimaMudanca = millis();
}

bool Campainha::detectar() {
    bool leitura = digitalRead(pino) == LOW;

    if (leitura != ultimaLeitura) {
        tempoUltimaMudanca = millis();
        ultimaLeitura = leitura;
    }

    if (millis() - tempoUltimaMudanca >= tempoDebounce) {
        bool acionamento = leitura && !estadoAnterior;
        estadoAnterior = leitura;

        return acionamento;
    }

    return false;
}