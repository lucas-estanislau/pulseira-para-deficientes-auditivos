#ifndef VIBRACAO_H
#define VIBRACAO_H

#include "pulso.h"

class Vibracao {
    private:
        const Pulso* pulsos; // A vibração é um array de pulsos com quantidade
        int quantidade;

    public:
        Vibracao(const Pulso* pulsos, int quantidade);

        static const Pulso campainha[3];
        static const Pulso emergencia[3];
        static const Pulso proximidadeLeve[5];
        static const Pulso notificacao[3];

        const Pulso* getPulsos() const;
        int getQuantidade() const;
};

#endif