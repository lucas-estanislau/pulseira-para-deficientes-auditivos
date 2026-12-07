#ifndef CAMPAINHA_H
#define CAMPAINHA_H

#include <Arduino.h>
#include "sensor.h"

class Campainha : public Sensor
{
    private:
        int pino;

        volatile bool interrupcaoPendente = false;
        portMUX_TYPE mux = portMUX_INITIALIZER_UNLOCKED;

        bool validando = false;
        unsigned long tempoUltimaMudanca = 0;
        const unsigned long tempoDebounce = 50;

        static void IRAM_ATTR interrupcao(void* arg);

    public:
        Campainha(int pino);

        void iniciar() override;
        bool detectar() override;
};

#endif