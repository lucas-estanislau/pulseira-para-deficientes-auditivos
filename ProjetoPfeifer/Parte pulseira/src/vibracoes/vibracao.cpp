#include "vibracao.h"

Vibracao::Vibracao(const Pulso* pulsos, int quantidade) {
    this->pulsos = pulsos;
    this->quantidade = quantidade;
}

const Pulso* Vibracao::getPulsos() const {
    return pulsos;
}

int Vibracao::getQuantidade() const {
    return quantidade;
}

const Pulso Vibracao::campainha[3] = {
    Pulso(130, 120), 
    Pulso(0, 100),   
    Pulso(130, 120)  
};

const Pulso Vibracao::emergencia[3] = {
    Pulso(255, 1000),
    Pulso(0, 150),
    Pulso(255, 1000)
};

const Pulso Vibracao::proximidadeLeve[5] = {
    Pulso(255, 200),
    Pulso(0, 150),
    Pulso(255, 200),
    Pulso(0, 150),
    Pulso(255, 200)
};

const Pulso Vibracao::notificacao[3] = {
    Pulso(255, 100),
    Pulso(0, 100),
    Pulso(255, 100)
};