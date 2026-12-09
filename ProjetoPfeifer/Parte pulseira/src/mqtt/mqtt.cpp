#include "mqtt.h"

Mqtt::Mqtt(Reprodutor& reprodutor) : clienteMqtt(wifiClient), reprodutor(reprodutor){ //Construtor que já inicializa o client mqtt com o wifi client
}

void Mqtt::iniciar() {
    Serial.println("Inicializando MQTT...");
    clienteMqtt.setServer(MQTT_SERVER, MQTT_PORT);
    clienteMqtt.setCallback(
    [this](char* topico, byte* mensagem, unsigned int tamanho) {
        receberMensagem(topico, mensagem, tamanho);
        }
    );
    conectarWifi();
}

//Conectar ao WIFI
void Mqtt::conectarWifi() {

     if (WiFi.status() == WL_CONNECTED) {
        return;
    }
    if (!wifiIniciado) {
        WiFi.begin(SSID, PASSWORD);
        wifiIniciado = true;
        ultimaTentativaWifi = millis();
        Serial.println("Conectando ao Wi-Fi...");
    }

    if (millis() - ultimaTentativaWifi >= 500) {
        ultimaTentativaWifi = millis();
        Serial.print(".");
    }
}

// Conectar ao broker MQTT
void Mqtt::conectarBrokerMQTT() {
    if (millis() - ultimaTentativaMQTT >= 5000) {
        ultimaTentativaMQTT = millis();
        Serial.print("Conectando ao MQTT...");
        if (clienteMqtt.connect(MQTT_ID, MQTT_USER, MQTT_SENHA)) {
            Serial.println("Conectado!");
            inscreverTopico("pfeifer/casa/eventos");
            // TESTE: publica o evento 1
            publicar("pfeifer/casa/eventos", "1");
        } else {
            Serial.print("Falha: ");
            Serial.println(clienteMqtt.state());
        }
    }
}

void Mqtt::atualizar() {
    if (WiFi.status() != WL_CONNECTED) {
        conectarWifi();
        return;
    }
    if(!clienteMqtt.connected()){
        conectarBrokerMQTT();
    }else{
        clienteMqtt.loop();
    }
}

//Método de publicar
void Mqtt::publicar(
    const char* topico,
    const char* mensagem
) {

    if (clienteMqtt.connected()) {

        if (clienteMqtt.publish(topico, mensagem)) {
            Serial.print("Publicado em ");
            Serial.print(topico);
            Serial.print(": ");
            Serial.println(mensagem);
        } else {
            Serial.println("Falha ao publicar!");
        }
    }
}

//Método de receber mensagem num tópico
void Mqtt::inscreverTopico(const char* topico) {
    if (clienteMqtt.connected()) {
        clienteMqtt.subscribe(topico);
        Serial.print("Inscrito no tópico: ");
        Serial.println(topico);
    }
}

void Mqtt::receberMensagem(char* topico, byte* mensagem, unsigned int tamanho) {

    Serial.println("\nMensagem recebida!");

    Serial.print("Tópico: ");
    Serial.println(topico);

    String conteudo = "";
    for (int i = 0; i < tamanho; i++) {
        conteudo += (char) mensagem[i];
    }

    Serial.print("Mensagem: ");
    Serial.println(conteudo);

    if (ehInteiroPositivo(std::string(conteudo.c_str()))) {
        int posicaoArrayVibracao = conteudo.toInt();
        if (posicaoArrayVibracao < (sizeof(Padroes::padroes) / sizeof(Padroes::padroes[0]))) {
                reprodutor.tocar(posicaoArrayVibracao);
        }
        else{
            Serial.println("Posição de array inexistente.");
        }
    }
    else{
        Serial.println("Mensagem não é um número.");
    }
}

bool Mqtt::ehInteiroPositivo(std::string texto) {
    return !texto.empty() &&
        std::all_of(texto.begin(), texto.end(), [](unsigned char c) {
            return std::isdigit(c);
    });
}