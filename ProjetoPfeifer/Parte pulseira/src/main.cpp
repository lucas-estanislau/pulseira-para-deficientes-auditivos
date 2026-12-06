
#include <Arduino.h>
#include "vibracoes/reprodutor/reprodutor.h"

#define PINO_MOTOR 12
#define PINO_BOTAO 3

Reprodutor reprodutor(PINO_MOTOR);

volatile bool interrupcaoSolicitada = false;
bool interrompido = false;
unsigned long inicio = 0;

bool testeCampainha = false;
bool testeEmergencia = false;
bool testeTelefone = false;
bool testeNotificacao = false;
bool testeFinalizado = false;


void IRAM_ATTR solicitarParada() {
    interrupcaoSolicitada = true;
}

void setup() {
    Serial.begin(115200);

    pinMode(PINO_MOTOR, OUTPUT);
    pinMode(PINO_BOTAO, INPUT_PULLUP);
    analogWrite(PINO_MOTOR, 0);

    inicio = millis();

    Serial.println("===== TESTE DE PRIORIDADES =====");

    Serial.println("1. Iniciando TELEFONE (prioridade 2)");
    attachInterrupt(digitalPinToInterrupt(PINO_BOTAO), solicitarParada, FALLING);
    reprodutor.tocar(2);
}

void loop() {
    if (interrupcaoSolicitada && !interrompido) {
        reprodutor.parar();

        Serial.println("\n===== TESTE FINALIZADO =====");
    }

    reprodutor.atualizar();
}
