#ifndef GAS_H
#define GAS_H

#include <Arduino.h>
#include "sensor.h"

class Gas : public Sensor {
    private:
        int pino;
        bool estadoAnterior;

    public:
        Gas(int pino);

        void iniciar() override;
        bool detectar() override;
};

#endif