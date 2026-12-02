#include "pulso.h"

Pulso::Pulso(int pwm, unsigned long duracao) {
    this->pwm = pwm;
    this->duracao = duracao;
}

int Pulso::getPwm() const {
    return pwm;
}

unsigned long Pulso::getDuracao() const {
    return duracao;
}

const Pulso curto(255, 200);
const Pulso longo(255, 1000);
const Pulso fraco(128, 300);
const Pulso pausa(0, 150);