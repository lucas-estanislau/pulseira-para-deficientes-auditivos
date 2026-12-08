#ifndef MQTT_H
#define MQTT_H

#include <PubSubClient.h>
#include <WiFi.h>
#include "secrets.h"
#include "../vibracoes/padroes.h"
#include "../vibracoes/reprodutor/reprodutor.h"


#include <algorithm>
#include <cctype>
#include <iterator>
#include <string>

class Mqtt{
    private:
        WiFiClient wifiClient;
        PubSubClient clienteMqtt;
        Reprodutor& reprodutor;


        //Variáveis de configuração de WIFI e Mqtt
        unsigned long ultimaTentativaWifi = 0;
        bool wifiIniciado = false;
        unsigned long ultimaTentativaMQTT = 0;
        bool ehInteiroPositivo(std::string texto);

    public:
        Mqtt(Reprodutor& reprodutor);
        void iniciar();
        void conectarWifi();
        void conectarBrokerMQTT();
        void atualizar();
        void publicar(const char* topico, const char* mensagem);
        void inscreverTopico(const char* topico);
        void receberMensagem(char* topico, byte* mensagem, unsigned int tamanho);
};
#endif