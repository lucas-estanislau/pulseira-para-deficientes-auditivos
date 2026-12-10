
#ifndef ULTRASSONICO_H
#define ULTRASSONICO_H

#include <Arduino.h>
#include "sensor.h"

class Ultrassonico : public Sensor {
    private:
        const int pinTrigger;
        const int pinEcho;

        unsigned long tempoLeitura = 500;
        unsigned long tempoAnterior = 0;

        unsigned long inicioTrigger = 0;
        bool triggerAtivo = false;

        volatile unsigned long inicioEcho = 0;
        volatile unsigned long fimEcho = 0;
        volatile bool medicaoPronta = false;

        float distanciaCalculada = 0;

        int distanciaMaxima = 15;
        int distanciaMinima = 1;

        bool novaMedicao = false;

        void IRAM_ATTR isrEcho();

    public:
        Ultrassonico(int pinTrigger, int pinEcho);

        void iniciar();
        void atualizar();

        float getDistancia() const;
        bool temNovaMedicao();
        String enviarPorcentagemProximidade();
        float obterPorcentagemProximidade();
};

#endif
