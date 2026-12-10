
#include "reprodutor.h"

Reprodutor::Reprodutor(int pinoMotor) {
    this->pinoMotor = pinoMotor;
}

int Reprodutor::obterPrioridade(int indice) const {
    // 0: campainha | 1: emergencia | 2: proximidadeLeve | 3: notificacao
    switch (indice) {
        case 1: return 3; // emergencia (maior prioridade)
        case 2: return 2; // proximidadeLeve
        case 0: return 1; // campainha
        case 3: return 0; // notificacao (menor prioridade)
        default: return 0;
    }
}

// Chamado pela interrupção do botão
void IRAM_ATTR Reprodutor::solicitarParada() {
    interrupcaoSolicitada = true;
}

void Reprodutor::tocar(int indice) {

    if (indice < 0 || indice >= 4) {
        return;
    }

    unsigned long agora = millis();

    //Caso a última vibração seja igual, ele dá um 'delay'
    if (indice == indiceAnterior &&
        agora - tempoUltimaVibracao < intervaloEntreVibracoesIguais) {

        Serial.println("REJEITADO! Aguardando intervalo entre vibracoes.");
        return;
    }


    int novaPrioridade = obterPrioridade(indice);

    // Não sobrepõe se já estiver tocando algo de prioridade maior ou igual
    if (tocando && novaPrioridade <= prioridadeAtual) {
        Serial.print("REJEITADO! Prioridade solicitada: ");
        Serial.print(novaPrioridade);
        Serial.print(" | Prioridade atual: ");
        Serial.println(prioridadeAtual);
        return;
    }

    Serial.print("ACEITO! Nova prioridade: ");
    Serial.println(novaPrioridade);

    vibracaoAtual = &Padroes::obterPadrao(indice);
    prioridadeAtual = novaPrioridade;
    indiceAnterior = indice;
    tempoUltimaVibracao = agora;

    indiceAtual = 0;
    ultimoTempo = millis();

    tocando = true;

    // Aplica imediatamente a intensidade do primeiro pulso
    analogWrite(pinoMotor, vibracaoAtual->getPulsos()[indiceAtual].getPwm());
}

void Reprodutor::atualizar() {

    // Verifica se existe uma solicitação de interrupção
    if (interrupcaoSolicitada) {
        interrupcaoSolicitada = false;
        parar();
        return;
    }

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

    if(!tocando){
        return;
    }

    Serial.println("\nDesligando vibracao...");

    // Desativa a reprodução
    tocando = false;

    // Remove a referência ao padrão atual
    vibracaoAtual = nullptr;

    // Reinicia o índice
    indiceAtual = 0;

    // Reseta a prioridade atual
    prioridadeAtual = -1;

    // Desliga o motor
    analogWrite(pinoMotor, 0);

    Serial.println("Vibracao desligada!");
}

bool Reprodutor::estaTocando() const {
    return tocando;
}