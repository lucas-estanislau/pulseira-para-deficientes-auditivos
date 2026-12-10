#include "padroes.h"

const Vibracao Padroes::padroes[4] = {
    Vibracao(Vibracao::campainha, 3),
    Vibracao(Vibracao::emergencia, 3),
    Vibracao(Vibracao::proximidadeLeve, 5),
    Vibracao(Vibracao::notificacao, 1)
};

const Vibracao& Padroes::obterPadrao(int indice){
    return padroes[indice];
}
