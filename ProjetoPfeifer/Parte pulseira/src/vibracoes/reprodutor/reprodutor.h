#ifndef REPRODUTOR_H
#define REPRODUTOR_H

#include <Arduino.h>
#include "../padroes.h"
#define PINO_MOTOR 26

class Reprodutor {
    private:
        const Vibracao* vibracaoAtual = nullptr;

        int indiceAtual = 0;
        unsigned long ultimoTempo = 0;

        bool tocando = false;

    public:
        void tocar(int indice);
        void atualizar();
        void parar();
};

#endif