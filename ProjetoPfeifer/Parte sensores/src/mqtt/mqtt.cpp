#include "mqtt.h"

Mqtt::Mqtt(const char* ssid, const char* senha,
           const char* broker, int porta)
    : mqttClient(wifiClient) {

    this->ssid = ssid;
    this->senha = senha;
    this->broker = broker;
    this->porta = porta;
}

void Mqtt::iniciar() {
    WiFi.mode(WIFI_STA);
    WiFi.begin(ssid, senha);

    mqttClient.setServer(broker, porta);
}

void Mqtt::atualizar() {
    if (WiFi.status() != WL_CONNECTED) {
        return;
    }

    if (!mqttClient.connected()) {
        if (millis() - ultimaTentativa >= intervaloReconexao) {
            ultimaTentativa = millis();

            if (mqttClient.connect("pfeifer-central")) {
                Serial.println("MQTT conectado!");
            } else {
                Serial.println("Falha na conexao MQTT!");
            }
        }

        return;
    }

    mqttClient.loop();
}

bool Mqtt::publicar(const char* topico, const char* mensagem) {
    if (!mqttClient.connected()) {
        return false;
    }

    return mqttClient.publish(topico, mensagem);
}