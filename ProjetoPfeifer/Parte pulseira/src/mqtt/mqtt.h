#ifndef MQTT_H
#define MQTT_H

#include <PubSubClient.h>
#include <WiFi.h>
#include "secrets.h"
class Mqtt{
    private:
        WiFiClient wifiClient;
        PubSubClient clienteMqtt;

        //Variáveis de configuração de WIFI e Mqtt
        unsigned long ultimaTentativaWifi = 0;
        bool wifiIniciado = false;
        unsigned long ultimaTentativaMQTT = 0;
        
    public:
        Mqtt();
        void iniciar();
        void conectarWifi();
        void conectarBrokerMQTT();
        void atualizar();
        void publicar(const char* topico, const char* mensagem);
        void inscreverTopico(const char* topico);
        void receberMensagem(char* topico, byte* mensagem, unsigned int tamanho);
};
#endif