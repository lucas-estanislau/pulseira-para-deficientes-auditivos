#include "reprodutor.h"

Reprodutor::Reprodutor(int pinoMotor) {
    this->pinoMotor = pinoMotor;
}

int Reprodutor::obterPrioridade(int indice) const {
    switch (indice) {
        case 1: return 3; // Emergencia
        case 2: return 2; // Proximidade leve
        case 0: return 1; // Campainha
        case 3: return 0; // Notificacao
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

    int novaPrioridade = obterPrioridade(indice);

    // Não interrompe uma vibração de prioridade maior ou igual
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

    indiceAtual = 0;
    ultimoTempo = millis();

    tocando = true;

    // Aplica imediatamente a intensidade do primeiro pulso
    analogWrite(
        pinoMotor,
        vibracaoAtual->getPulsos()[indiceAtual].getPwm()
    );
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

    unsigned long agora = millis();

    const Pulso* pulsos = vibracaoAtual->getPulsos();

    const Pulso& pulsoAtual = pulsos[indiceAtual];

    // Verifica se a duração do pulso terminou
    if (agora - ultimoTempo >= pulsoAtual.getDuracao()) {

        indiceAtual++;

        // Reinicia o padrão ao chegar ao final
        if (indiceAtual >= vibracaoAtual->getQuantidade()) {
            indiceAtual = 0;
        }

        ultimoTempo = agora;

        analogWrite(
            pinoMotor,
            pulsos[indiceAtual].getPwm()
        );
    }
}

void Reprodutor::parar() {

    if (!tocando) {
        return;
    }

    Serial.println("\nDesligando vibracao...");

    tocando = false;
    vibracaoAtual = nullptr;
    indiceAtual = 0;
    prioridadeAtual = -1;

    analogWrite(pinoMotor, 0);

    Serial.println("Vibracao desligada!");
}

bool Reprodutor::estaTocando() const {
    return tocando;
}