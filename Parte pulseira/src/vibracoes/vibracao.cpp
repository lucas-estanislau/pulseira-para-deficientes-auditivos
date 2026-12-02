#include "vibracao.h"

Vibracao::Vibracao(const Pulso* pulsos, int quantidade) {
    this->pulsos = pulsos;
    this->quantidade = quantidade;
}

const Pulso* Vibracao::getPulsos() {
    return pulsos;
}

int Vibracao::getQuantidade() {
    return quantidade;
}

const Pulso Vibracao::campainha[3] = {
    Pulso::curto,
    Pulso::pausa,
    Pulso::curto
};

const Pulso Vibracao::emergencia[3] = {
    Pulso::longo,
    Pulso::pausa,
    Pulso::longo
};

const Pulso Vibracao::telefone[5] = {
    Pulso::curto,
    Pulso::pausa,
    Pulso::curto,
    Pulso::pausa,
    Pulso::curto
};