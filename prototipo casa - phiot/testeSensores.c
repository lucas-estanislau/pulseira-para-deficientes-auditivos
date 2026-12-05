
#include <WiFi.h>
#include <PubSubClient.h>

const char *ssid = "Wokwi-GUEST";
const char *senha = "";

// Pinos
const int botao = 27;
const int sensorGas = 34;

// Broker MQTT
const char *broker = "test.mosquitto.org";
const int porta = 1883;

// Topicos MQTT
const char *topicoCampainha = "pfeifer/casa/campainha";
const char *topicoGas = "pfeifer/casa/gas";
const char *topicoAlerta = "pfeifer/casa/alerta";

WiFiClient espClient;
PubSubClient mqtt(espClient);

// Controle do botao
int estadoAnterior = HIGH;

// Controle do sensor
int leituraGas = 0;
int leituraAnterior = -1;

// Controle de deteccao
const int limiteGas = 2500;
int leiturasAltas = 0;
bool alertaAtivo = false;

// Conexao MQTT
void conectarMQTT()
{
    while (!mqtt.connected())
    {
        Serial.println("Conectando ao broker MQTT...");

        String id = "pfeifer-casa-";
        id += String(random(0x7FFFFFFF), HEX);

        if (mqtt.connect(id.c_str()))
        {
            Serial.println("MQTT conectado!");
        }
        else
        {
            Serial.print("Erro: ");
            Serial.println(mqtt.state());
            delay(3000);
        }
    }
}

void setup()
{
    Serial.begin(115200);

    pinMode(botao, INPUT_PULLUP);

    WiFi.begin(ssid, senha, 6);

    Serial.println("Conectando ao Wi-Fi...");

    while (WiFi.status() != WL_CONNECTED)
    {
        delay(500);
        Serial.print(".");
    }

    Serial.println("\nWi-Fi conectado!");

    mqtt.setServer(broker, porta);

    conectarMQTT();

    Serial.println("Central residencial pronta!");
}

void loop()
{
    if (!mqtt.connected())
    {
        conectarMQTT();
    }

    mqtt.loop();

    // Leitura do botao
    int estadoAtual = digitalRead(botao);

    if (estadoAnterior == HIGH && estadoAtual == LOW)
    {

        if (mqtt.publish(topicoCampainha, "1"))
        {
            Serial.println("Campainha acionada!");
            Serial.println("Alerta enviado para a pulseira!");
        }
        else
        {
            Serial.println("Falha ao enviar alerta!");
        }
    }

    estadoAnterior = estadoAtual;

    // Leitura do sensor MQ-2
    leituraGas = analogRead(sensorGas);

    Serial.print("Leitura do gas: ");
    Serial.println(leituraGas);

    // Publica leitura quando houver alteracao
    if (leituraGas != leituraAnterior)
    {

        char mensagem[10];
        sprintf(mensagem, "%d", leituraGas);

        if (mqtt.publish(topicoGas, mensagem))
        {
            Serial.println("Leitura do gas enviada via MQTT!");
        }

        leituraAnterior = leituraGas;
    }

    // Verificacao de possivel incendio
    if (leituraGas > limiteGas)
    {

        leiturasAltas++;

        Serial.print("Leituras acima do limite: ");
        Serial.println(leiturasAltas);

        // Exige 3 leituras consecutivas
        if (leiturasAltas >= 3 && !alertaAtivo)
        {

            Serial.println("ALERTA: POSSIVEL INCENDIO!");

            if (mqtt.publish(topicoAlerta, "POSSIVEL_INCENDIO"))
            {
                Serial.println("Alerta enviado via MQTT!");
                alertaAtivo = true;
            }
        }
    }
    else
    {

        leiturasAltas = 0;

        // Verifica se o alerta pode ser encerrado
        if (alertaAtivo)
        {

            Serial.println("Leitura normalizada!");

            if (mqtt.publish(topicoAlerta, "NORMAL"))
            {
                Serial.println("Situacao normal enviada via MQTT!");
                alertaAtivo = false;
            }
        }
    }

    delay(1000);
}
