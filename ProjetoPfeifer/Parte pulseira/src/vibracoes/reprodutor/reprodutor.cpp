#include "reprodutor.h"

void Reprodutor::tocar(int indice) {
    vibracaoAtual = &Padroes::obterPadrao(indice);

    indiceAtual = 0;
    ultimoTempo = 0;

    tocando = true;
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
        analogWrite(PINO_MOTOR, pulsos[indiceAtual].getPwm());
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
    analogWrite(PINO_MOTOR, 0);
}