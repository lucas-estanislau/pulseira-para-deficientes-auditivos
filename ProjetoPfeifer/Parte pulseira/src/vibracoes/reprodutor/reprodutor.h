#ifndef REPRODUTOR_H
#define REPRODUTOR_H

#include "../padroes.h"
#include <Arduino.h>

class Reprodutor {
    private:
        const Vibracao* vibracaoAtual = nullptr;
        int pinoMotor;

        int indiceAtual = 0;
        unsigned long ultimoTempo = 0;
        bool tocando = false;

    public:
        Reprodutor(int pinoMotor);
        void tocar(int indice);
        void atualizar();
        void parar();
};

#endif