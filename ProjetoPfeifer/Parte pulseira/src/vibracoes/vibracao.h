#ifndef VIBRACAO_H
#define VIBRACAO_H

#include <Arduino.h>
#include "pulso.h"

class Vibracao {
    private:
        const Pulso* pulsos;
        int quantidade;

    public:
        Vibracao(const Pulso* pulsos, int quantidade);

        static const Pulso campainha[3];
        static const Pulso emergencia[3];
        static const Pulso telefone[5];
        static const Pulso notificacao[1];

        const Pulso* getPulsos() const;
        int getQuantidade() const;
};

#endif