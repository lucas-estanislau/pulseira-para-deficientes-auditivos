#include "reprodutor.h"

Reprodutor::Reprodutor(int pinoMotor) {
    this->pinoMotor = pinoMotor;
}

void Reprodutor::tocar(int indice) {
    vibracaoAtual = &Padroes::obterPadrao(indice);

    indiceAtual = 0;
    ultimoTempo = millis();

    tocando = true;

    // Aplica imediatamente a intensidade do primeiro pulso
    analogWrite(pinoMotor, vibracaoAtual->getPulsos()[indiceAtual].getPwm());
}

void Reprodutor::atualizar() {

    // Verifica se existe uma reprodução ativa
    if (!tocando || vibracaoAtual == nullptr) {
        return;
    }

    // Obtém o tempo atual
    unsigned long agora = millis();

    // Obtém os pulsos do padrão selecionado
    const Pulso* pulsos = vibracaoAtual->getPulsos();

    // Obtém o pulso atual
    const Pulso& pulsoAtual = pulsos[indiceAtual];

    // Verifica se a duração do pulso terminou
    if (agora - ultimoTempo >= pulsoAtual.getDuracao()) {

        // Avança para o próximo pulso
        indiceAtual++;

        // Verifica se chegou ao final do padrão
        if (indiceAtual >= vibracaoAtual->getQuantidade()) {
            indiceAtual = 0;
        }

        // Atualiza o instante de início do próximo pulso
        ultimoTempo = agora;

        // Aplica a intensidade do próximo pulso
        analogWrite(pinoMotor, pulsos[indiceAtual].getPwm());
    }
}

void Reprodutor::parar() {

    // Desativa a reprodução
    tocando = false;

    // Remove a referência ao padrão atual
    vibracaoAtual = nullptr;

    // Reinicia o índice
    indiceAtual = -1;

    // Desliga o motor
    analogWrite(pinoMotor, 0);
}