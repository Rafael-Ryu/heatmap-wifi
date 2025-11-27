#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <PubSubClient.h>
#include <ArduinoJson.h>
#include "config.h"

// Objetos WiFi e MQTT
WiFiClientSecure espClient;
PubSubClient client(espClient);

// Variáveis de controle
unsigned long lastMsg = 0;
const long interval = 2000; // 2 segundos
int reconnectAttempts = 0;
const int maxReconnectAttempts = 5;

// Função para conectar ao WiFi
void setupWiFi() {
  delay(10);
  Serial.println();
  Serial.print("Conectando ao WiFi: ");
  Serial.println(WIFI_SSID);

  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  int attempts = 0;
  while (WiFi.status() != WL_CONNECTED && attempts < 20) {
    delay(500);
    Serial.print(".");
    attempts++;
  }

  if (WiFi.status() == WL_CONNECTED) {
    Serial.println();
    Serial.println("WiFi conectado!");
    Serial.print("Endereço IP: ");
    Serial.println(WiFi.localIP());
    Serial.print("SSID: ");
    Serial.println(WiFi.SSID());
  } else {
    Serial.println();
    Serial.println("Falha ao conectar ao WiFi!");
  }
}

// Função de callback MQTT (não utilizada neste projeto, mas necessária)
void callback(char* topic, byte* payload, unsigned int length) {
  // Não precisamos receber mensagens, mas a função é obrigatória
}

// Função para conectar ao broker MQTT
void reconnectMQTT() {
  // Loop até conseguir conectar ou atingir máximo de tentativas
  while (!client.connected() && reconnectAttempts < maxReconnectAttempts) {
    Serial.print("Tentando conectar ao MQTT... Tentativa ");
    Serial.print(reconnectAttempts + 1);
    Serial.print("/");
    Serial.println(maxReconnectAttempts);

    // Tenta conectar
    if (client.connect(MQTT_CLIENT_ID, MQTT_USERNAME, MQTT_PASSWORD)) {
      Serial.println("MQTT conectado!");
      reconnectAttempts = 0; // Reset contador
    } else {
      Serial.print("Falha na conexão MQTT, rc=");
      Serial.print(client.state());
      Serial.println(" - Tentando novamente em 5 segundos");
      reconnectAttempts++;
      delay(5000);
    }
  }

  if (!client.connected()) {
    Serial.println("Máximo de tentativas de reconexão atingido. Reiniciando em 10 segundos...");
    delay(10000);
    ESP.restart();
  }
}

// Função para publicar dados RSSI
void publishRSSI() {
  if (!client.connected()) {
    reconnectMQTT();
  }

  // Lê o RSSI atual
  int32_t rssi = WiFi.RSSI();

  // Imprime na Serial
  Serial.print("RSSI: ");
  Serial.print(rssi);
  Serial.println(" dBm");

  // Cria JSON com os dados
  StaticJsonDocument<200> doc;
  doc["device_id"] = MQTT_CLIENT_ID;
  doc["rssi"] = rssi;
  doc["timestamp"] = millis() / 1000; // Timestamp em segundos desde o boot
  doc["ssid"] = WiFi.SSID();

  // Serializa JSON
  char jsonBuffer[200];
  serializeJson(doc, jsonBuffer);

  // Publica no MQTT
  if (client.publish(MQTT_TOPIC, jsonBuffer)) {
    Serial.print("Publicado no tópico ");
    Serial.print(MQTT_TOPIC);
    Serial.print(": ");
    Serial.println(jsonBuffer);
  } else {
    Serial.println("Falha ao publicar mensagem");
  }

  Serial.println("---");
}

void setup() {
  // Inicializa Serial
  Serial.begin(115200);
  delay(1000);

  Serial.println();
  Serial.println("ESP32 WiFi RSSI Monitor");
  Serial.println();

  // Conecta ao WiFi
  setupWiFi();

  // Configuração TLS/SSL
  espClient.setInsecure();

  // Configura servidor MQTT
  client.setServer(MQTT_BROKER, MQTT_PORT);
  client.setCallback(callback);

  // Conecta ao MQTT
  reconnectMQTT();

  Serial.println("Sistema pronto!");
  Serial.println();
}

void loop() {
  // Verifica conexão WiFi
  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("WiFi desconectado! Reconectando...");
    setupWiFi();
  }

  // Mantém conexão MQTT ativa
  if (!client.connected()) {
    reconnectMQTT();
  }
  client.loop();

  // Publica RSSI a cada intervalo definido
  unsigned long now = millis();
  if (now - lastMsg >= interval) {
    lastMsg = now;
    publishRSSI();
  }
}
