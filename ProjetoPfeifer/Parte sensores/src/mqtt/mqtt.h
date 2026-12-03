#ifndef MQTT_H
#define MQTT_H

#include <Arduino.h>
#include <WiFi.h>
#include <PubSubClient.h>

class Mqtt
{
private:
    WiFiClient wifiClient;
    PubSubClient mqttClient;

    const char *ssid;
    const char *senha;

    const char *broker;
    int porta;

    unsigned long ultimaTentativa = 0;
    const unsigned long intervaloReconexao = 5000;

public:
    Mqtt(const char *ssid, const char *senha,
         const char *broker, int porta);

    void iniciar();
    void atualizar();
    bool publicar(const char *topico, const char *mensagem);
};

#endif