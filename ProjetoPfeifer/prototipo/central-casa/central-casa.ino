 #include <WiFi.h>
#include <PubSubClient.h>

const int botao = 26;

// Wi-Fi
const char* ssid = "NPITI-IoT";
const char* senha = "NPITI-IoT";

// Broker MQTT
const char* broker = "test.mosquitto.org";
const int porta = 1883;

// Topico da campainha
const char* topico = "pfeifer/casa/campainha";

WiFiClient espClient;
PubSubClient mqtt(espClient);

// Controle do botao
int estadoAnterior = HIGH;

// Conexao MQTT
void conectarMQTT() {
  while (!mqtt.connected()) {
    Serial.println("Conectando ao broker MQTT...");

    String id = "pfeifer-casa-";
    id += String(random(0x7FFFFFFF), HEX);

    if (mqtt.connect(id.c_str())) {
      Serial.println("MQTT conectado!");
    } else {
      Serial.print("Erro: ");
      Serial.println(mqtt.state());
      delay(3000);
    }
  }
}

void setup() {
  Serial.begin(115200);

  pinMode(botao, INPUT_PULLUP);

  WiFi.begin(ssid, senha, 6);

  Serial.println("Conectando ao Wi-Fi...");

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nWi-Fi conectado!");

  mqtt.setServer(broker, porta);

  conectarMQTT();

  Serial.println("Central residencial pronta!");
}

void loop() {
  if (!mqtt.connected()) {
    conectarMQTT();
  }

  mqtt.loop();

  int estadoAtual = digitalRead(botao);

  // Detectar o pressionamento do botao
  if (estadoAnterior == HIGH && estadoAtual == LOW) {

    if (mqtt.publish(topico, "1")) {
      Serial.println("Campainha acionada!");
      Serial.println("Alerta enviado para a pulseira!");
    } else {
      Serial.println("Falha ao enviar alerta!");
    }
  }

  estadoAnterior = estadoAtual;

  delay(30);
}