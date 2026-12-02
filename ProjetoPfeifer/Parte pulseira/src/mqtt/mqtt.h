#ifndef MQTT_H
#define MQTT_H

#include <PubSubClient.h>
#include <WiFi.h>
class Mqtt{
    private:
        // CREDENCIAIS DO WI-FI
        const char* ssid = "Naninha";
        const char* password = "Naninha0902";

        // ENDEREÇO DO BROKER MQTT
        const char* mqtt_server = "10.0.0.182";
        const int mqtt_port = 1883;
        const char* user = "sensorCaixaDAgua";
        const char* senha = "SensorJuvam987601056";

        WiFiClient wifiClient;
        PubSubClient clienteMqtt;
        const char* id = "CaixaJuvam";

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