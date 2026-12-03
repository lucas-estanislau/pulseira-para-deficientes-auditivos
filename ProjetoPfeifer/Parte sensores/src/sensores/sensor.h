#ifndef SENSOR_H
#define SENSOR_H

#include <Arduino.h>

class Sensor {
    private:
    int pino;
    bool estadoAnterior;
    bool ultimaLeitura;

    unsigned long tempoUltimaMudanca;
    const unsigned long tempoDebounce = 50;

    public:
        virtual void iniciar() = 0;
        virtual bool detectar() = 0;

        virtual ~Sensor() = default;
};

#endif