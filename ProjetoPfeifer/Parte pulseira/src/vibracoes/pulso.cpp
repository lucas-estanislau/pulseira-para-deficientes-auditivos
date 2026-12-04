#include "pulso.h"

Pulso::Pulso(int pwm, unsigned long duracao) {
    this->pwm = pwm;
    this->duracao = duracao;
}

int Pulso::getPwm() const{
    return pwm;
}

unsigned long Pulso::getDuracao() const{
    return duracao;
}
