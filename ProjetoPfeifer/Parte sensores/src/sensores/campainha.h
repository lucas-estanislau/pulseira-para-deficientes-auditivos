#ifndef CAMPAINHA_H
#define CAMPAINHA_H

#include <Arduino.h>
#include "sensor.h"

class Campainha : public Sensor
{
    private:
        int pino;
        bool estadoAnterior;
        bool ultimaLeitura;

        unsigned long tempoUltimaMudanca;
        const unsigned long tempoDebounce = 50;

    public:
        Campainha(int pino);

        void iniciar() override;
        bool detectar() override;
    };

#endif