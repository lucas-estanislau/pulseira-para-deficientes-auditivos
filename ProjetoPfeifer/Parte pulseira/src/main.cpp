#include <Arduino.h>
#include "./vibracoes/padroes.h"

const int PINO_MOTOR = 25;
const int FREQUENCIA = 1000;
const int RESOLUCAO = 8;

const Vibracao* vibracaoAtual = nullptr;

int pulsoAtual = 0;
unsigned long tempoInicial = 0;

bool vibrando = false;

void iniciarVibracao(const Vibracao& vibracao) {
    vibracaoAtual = &vibracao;
    pulsoAtual = 0;
    tempoInicial = millis();
    vibrando = true;

    ledcWrite(
        PINO_MOTOR,
        vibracaoAtual->getPulsos()[0].getPwm()
    );
}

void atualizarVibracao() {
    if (!vibrando) return;

    const Pulso* pulsos = vibracaoAtual->getPulsos();

    if (millis() - tempoInicial >= 
        pulsos[pulsoAtual].getDuracao()) {

        pulsoAtual++;

        // Verifica se a vibração terminou
        if (pulsoAtual >= vibracaoAtual->getQuantidade()) {
            ledcWrite(PINO_MOTOR, 0);
            vibrando = false;
            return;
        }

        // Inicia o próximo pulso
        tempoInicial = millis();

        ledcWrite(
            PINO_MOTOR,
            pulsos[pulsoAtual].getPwm()
        );
    }
}

void setup() {
    Serial.begin(115200);

    ledcAttach(PINO_MOTOR, FREQUENCIA, RESOLUCAO);
    ledcWrite(PINO_MOTOR, 0);

    iniciarVibracao(Padroes::padroes[0]);
}

void loop() {
    atualizarVibracao();
}