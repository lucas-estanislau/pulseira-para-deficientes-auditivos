#include <WiFi.h>
#include <PubSubClient.h>

const int led = 5;
const int botao = 3;

// Wi-Fi
const char* ssid = "NPITI-IoT";
const char* senha = "NPITI-IoT";

// Broker MQTT
const char* broker = "test.mosquitto.org";
const int porta = 1883;

WiFiClient espClient;
PubSubClient mqtt(espClient);

// Controle da vibracao
bool alertaAtivo = false;
int etapa = 0;
unsigned long tempoAnterior = 0;

// Iniciar alerta
void iniciarAlerta() {
  if (!alertaAtivo) {
    alertaAtivo = true;
    etapa = 0;
    tempoAnterior = millis();

    analogWrite(led, 255);

    Serial.println("Alerta iniciado!");
  }
}

// Interromper alerta
void pararAlerta() {
  alertaAtivo = false;
  etapa = 0;

  analogWrite(led, 0);

  Serial.println("Alerta reconhecido pelo usuario!");
}

// Repetir padrao da campainha
void atualizarVibracao() {
  if (!alertaAtivo) {
    return;
  }

  unsigned long agora = millis();

  switch (etapa) {
    case 0:
      if (agora - tempoAnterior >= 1000) {
        analogWrite(led, 64);
        tempoAnterior = agora;
        etapa = 1;
      }
      break;

    case 1:
      if (agora - tempoAnterior >= 500) {
        analogWrite(led, 0);
        tempoAnterior = agora;
        etapa = 2;
      }
      break;

    case 2:
      if (agora - tempoAnterior >= 500) {
        analogWrite(led, 255);
        tempoAnterior = agora;
        etapa = 0;
      }
      break;
  }
}

// Recebimento de mensagens MQTT
void callback(char* topic, byte* payload,
              unsigned int length) {

  String mensagem = "";

  for (unsigned int i = 0; i < length; i++) {
    mensagem += (char)payload[i];
  }

  Serial.print("Topico: ");
  Serial.println(topic);

  Serial.print("Mensagem: ");
  Serial.println(mensagem);

  if (mensagem == "1") {
    if (String(topic) == "pfeifer/casa/campainha") {
      iniciarAlerta();
    }
  }
}

// Conexao MQTT
void conectarMQTT() {
  if (mqtt.connected()) {
    return;
  }

  static unsigned long ultimaTentativa = 0;

  if (millis() - ultimaTentativa < 3000) {
    return;
  }

  ultimaTentativa = millis();

  Serial.println("Conectando ao broker MQTT...");

  String id = "pfeifer-pulseira-";
  id += String(random(0x7FFFFFFF), HEX);

  if (mqtt.connect(id.c_str())) {
    Serial.println("MQTT conectado!");

    mqtt.subscribe("pfeifer/casa/campainha");
    mqtt.subscribe("pfeifer/casa/baba");
    mqtt.subscribe("pfeifer/casa/incendio");

    Serial.println("Topicos inscritos!");
  } else {
    Serial.print("Erro: ");
    Serial.println(mqtt.state());
  }
}

void setup() {
  Serial.begin(115200);

  pinMode(led, OUTPUT);
  pinMode(botao, INPUT_PULLUP);

  analogWrite(led, 0);

  WiFi.begin(ssid, senha, 6);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nWi-Fi conectado!");

  mqtt.setServer(broker, porta);
  mqtt.setCallback(callback);
  mqtt.setSocketTimeout(1);
}

void loop() {

  // Verificar botao
  if (alertaAtivo && digitalRead(botao) == LOW) {
    pararAlerta();
  }

  // Atualizar vibracao
  atualizarVibracao();

  // Manter comunicacao MQTT
  if (mqtt.connected()) {
    mqtt.loop();
  } else if (!alertaAtivo) {
    conectarMQTT();
  }
}