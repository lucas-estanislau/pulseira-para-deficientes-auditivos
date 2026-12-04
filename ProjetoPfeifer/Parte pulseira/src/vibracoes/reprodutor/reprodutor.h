#ifndef REPRODUTOR_H
#define REPRODUTOR_H

#include "../padroes.h"
#include <Arduino.h>

class Reprodutor {
    private:
        const Vibracao* vibracaoAtual = nullptr;
        int pinoMotor;

        int indiceAtual = 0;
        int prioridadeAtual = -1;
        unsigned long ultimoTempo = 0;
        bool tocando = false;

        int obterPrioridade(int indice) const;

    public:
        Reprodutor(int pinoMotor);
        void tocar(int indice);
        void atualizar();
        void parar();
        bool estaTocando() const;
};

#endif