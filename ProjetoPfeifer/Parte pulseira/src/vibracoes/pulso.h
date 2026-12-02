
#ifndef PULSO_H
#define PULSO_H

#include <Arduino.h>

class Pulso{
    private:
        int pwm;
        unsigned long duracao;

    public:
        Pulso(int pwm, unsigned long duracao);
        int getPwm() const;
        unsigned long getDuracao() const;
        
        static const Pulso curto;
        static const Pulso longo;
        static const Pulso fraco;
        static const Pulso pausa;
};
#endif