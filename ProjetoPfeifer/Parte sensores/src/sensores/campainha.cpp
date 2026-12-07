#include "campainha.h"

Campainha::Campainha(int pino) {
    this->pino = pino;
}

void Campainha::iniciar() {
    pinMode(pino, INPUT_PULLUP);

    attachInterruptArg(
        pino,
        interrupcao,
        this,
        FALLING
    );
}

void IRAM_ATTR Campainha::interrupcao(void* arg) {
    Campainha* campainha = static_cast<Campainha*>(arg);

    portENTER_CRITICAL_ISR(&campainha->mux);
    campainha->interrupcaoPendente = true;
    portEXIT_CRITICAL_ISR(&campainha->mux);
}

bool Campainha::detectar() {
    portENTER_CRITICAL(&mux);
    bool pendente = interrupcaoPendente;
    interrupcaoPendente = false;
    portEXIT_CRITICAL(&mux);

    if (pendente) {
        tempoUltimaMudanca = millis();
        validando = true;
    }

    if (validando &&
        millis() - tempoUltimaMudanca >= tempoDebounce) {

        validando = false;

        return digitalRead(pino) == LOW;
    }

    return false;
}