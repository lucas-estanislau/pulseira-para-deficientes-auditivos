#ifndef PADRAO_H
#define PADRAO_H

#include "vibracao.h"

class Padroes {
    public:
        static const Vibracao& obterPadrao(int indice);
        static const Vibracao padroes[4];

};

#endif