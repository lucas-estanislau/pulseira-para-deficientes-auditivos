
#include <Arduino.h>
#include "vibracoes/reprodutor/reprodutor.h"

#define PINO_MOTOR 12

Reprodutor reprodutor(PINO_MOTOR);

unsigned long inicio = 0;

bool testeCampainha = false;
bool testeEmergencia = false;
bool testeTelefone = false;
bool testeNotificacao = false;
bool testeFinalizado = false;

void setup() {
    Serial.begin(115200);

    pinMode(PINO_MOTOR, OUTPUT);
    analogWrite(PINO_MOTOR, 0);

    inicio = millis();

    Serial.println("===== TESTE DE PRIORIDADES =====");

    Serial.println("1. Iniciando TELEFONE (prioridade 2)");
    reprodutor.tocar(2);
}

void loop() {
    reprodutor.atualizar();

    unsigned long tempo = millis() - inicio;

    // 2 segundos: tenta campainha (prioridade 1)
    if (tempo >= 2000 && !testeCampainha) {
        testeCampainha = true;

        Serial.println("\n2. Tentando CAMPAINHA (prioridade 1)");
        reprodutor.tocar(0);
    }

    // 4 segundos: tenta emergência (prioridade 3)
    if (tempo >= 4000 && !testeEmergencia) {
        testeEmergencia = true;

        Serial.println("\n3. Tentando EMERGENCIA (prioridade 3)");
        reprodutor.tocar(1);
    }

    // 6 segundos: tenta telefone (prioridade 2)
    if (tempo >= 6000 && !testeTelefone) {
        testeTelefone = true;

        Serial.println("\n4. Tentando TELEFONE (prioridade 2)");
        reprodutor.tocar(2);
    }

    // 8 segundos: tenta notificação (prioridade 0)
    if (tempo >= 8000 && !testeNotificacao) {
        testeNotificacao = true;

        Serial.println("\n5. Tentando NOTIFICACAO (prioridade 0)");
        reprodutor.tocar(3);
    }

    // 10 segundos: encerra o teste
    if (tempo >= 10000 && !testeFinalizado) {
        testeFinalizado = true;

        reprodutor.parar();

        Serial.println("\n===== TESTE FINALIZADO =====");
    }
}
