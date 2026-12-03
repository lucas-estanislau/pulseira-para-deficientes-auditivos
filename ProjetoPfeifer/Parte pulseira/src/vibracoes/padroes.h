#ifndef PADRAO_H
#define PADRAO_H

#include "vibracao.h"

class Padroes {
    private:
        static const Vibracao padroes[4];
    public:
        static const Vibracao& obterPadrao(int indice);

};

#endif