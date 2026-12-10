
#include "ultrassonico.h"

Ultrassonico::Ultrassonico(int pinTrigger, int pinEcho)
    : pinTrigger(pinTrigger), pinEcho(pinEcho)
{
}

void Ultrassonico::iniciar()
{
    pinMode(pinTrigger, OUTPUT);
    pinMode(pinEcho, INPUT);

    digitalWrite(pinTrigger, LOW);

    attachInterruptArg(
        pinEcho,
        isrEchoHandler,
        this,
        CHANGE);
}

void IRAM_ATTR Ultrassonico::isrEchoHandler(void* arg) {
    Ultrassonico* sensor = static_cast<Ultrassonico*>(arg);
    sensor->isrEcho();
}

void IRAM_ATTR Ultrassonico::isrEcho()
{

    if (digitalRead(pinEcho) == HIGH)
    {
        inicioEcho = micros();
    }
    else
    {
        fimEcho = micros();
        medicaoPronta = true;
    }
}

void Ultrassonico::atualizar()
{

    // Dispara uma nova medição a cada 500 ms
    if (!triggerAtivo && millis() - tempoAnterior >= tempoLeitura)
    {
        tempoAnterior = millis();

        digitalWrite(pinTrigger, HIGH);
        inicioTrigger = micros();
        triggerAtivo = true;
    }

    // Finaliza o pulso Trigger após 10 microssegundos
    if (triggerAtivo && micros() - inicioTrigger >= 10)
    {
        digitalWrite(pinTrigger, LOW);
        triggerAtivo = false;
    }

    // Verifica se a medição foi concluída
    if (medicaoPronta)
    {

        noInterrupts();

        unsigned long tempoEcho = fimEcho - inicioEcho;
        medicaoPronta = false;

        interrupts();

        distanciaCalculada = tempoEcho * 0.0343 / 2;

        if (distanciaCalculada < distanciaMinima ||
            distanciaCalculada > distanciaMaxima)
        {

            distanciaCalculada = 0;
        }

        novaMedicao = true;
    }
}

float Ultrassonico::getDistancia() const
{
    return distanciaCalculada;
}

bool Ultrassonico::temNovaMedicao()
{

    if (!novaMedicao)
    {
        return false;
    }

    novaMedicao = false;
    return true;
}

const char* Ultrassonico::enviarPorcentagemProximidade() {

    if (distanciaCalculada <= distanciaMaxima * 0.5f) {
        return "1";
    }
    else{
        return "";
    }
}

float Ultrassonico::obterPorcentagemProximidade()
{
    return (distanciaCalculada * 100.0f) / distanciaMaxima;
}