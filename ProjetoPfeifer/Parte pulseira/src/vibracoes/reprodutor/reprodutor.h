#ifndef REPRODUTOR_H
#define REPRODUTOR_H

#include "../padroes.h"
#include <Arduino.h>

class Reprodutor {
    private:
        const Vibracao* vibracaoAtual = nullptr;
        int pinoMotor;

        int indiceAtual = 0;
        int indiceAnterior = -1;
        unsigned long tempoUltimaVibracao = 0;  
        const unsigned long intervaloEntreVibracoesIguais = 1000;

        int prioridadeAtual = -1;
        unsigned long ultimoTempo = 0;
        bool tocando = false;

        volatile bool interrupcaoSolicitada = false;

        int obterPrioridade(int indice) const;
        void parar();

    public:
        Reprodutor(int pinoMotor);
        void tocar(int indice);
        void atualizar();
        bool estaTocando() const;
        void IRAM_ATTR solicitarParada();
};

#endif