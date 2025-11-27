# ESP32 WiFi RSSI Monitor com HiveMQ

## Requisitos

### Hardware
- ESP32-WROOM-32 (ou compatível)
- Cabo USB para programação
- Computador com porta USB

### Software
- [Arduino IDE](https://www.arduino.cc/en/software) (versão 2.0 ou superior recomendada)
- Bibliotecas Arduino:
  - `WiFi.h` (nativa do ESP32)
  - `WiFiClientSecure.h` (nativa do ESP32)
  - `PubSubClient` (para MQTT)
  - `ArduinoJson` (para manipulação de JSON)
- Conta no [HiveMQ Cloud](https://www.hivemq.com/mqtt-cloud-broker/) (gratuita)

### Configurar Credenciais

1. Navegue até a pasta `esp32_wifi_monitor/`
2. Copie o arquivo `config.h.example` e renomeie para `config.h`:
   ```bash
   cp config.h.example config.h
   ```
3. Edite o arquivo `config.h` com suas credenciais:

```cpp
// WiFi
#define WIFI_SSID "SuaRedeWiFi"
#define WIFI_PASSWORD "SuaSenhaWiFi"

// HiveMQ
#define MQTT_BROKER "seu-cluster.hivemq.cloud"
#define MQTT_PORT 8883
#define MQTT_USERNAME "seu_usuario"
#define MQTT_PASSWORD "sua_senha"
#define MQTT_CLIENT_ID "ESP32_WROOM_32"
#define MQTT_TOPIC "esp32/wifi/rssi"
```

## Usando a Dashboard Web

### Configuração da Dashboard

1. Abra o arquivo `web_dashboard/index.html` em um navegador web moderno (Chrome, Firefox, Edge)
2. Preencha os campos de configuração:
   - **Broker HiveMQ:** URL do seu cluster (ex: `a1b2c3d4.s1.eu.hivemq.cloud`)
   - **Porta WebSocket:** `8884` (porta padrão para WSS do HiveMQ)
   - **Username:** seu username do HiveMQ
   - **Password:** sua senha do HiveMQ
   - **Tópico MQTT:** `esp32/wifi/rssi` (ou o tópico que você definiu)
3. Clique em **"Conectar ao HiveMQ"**
4. Aguarde a conexão (status deve mudar para "Conectado")

### Interpretando o Gráfico

O gráfico mostra a evolução do RSSI em tempo real:

- **Eixo Y:** RSSI em dBm (valores negativos, quanto mais próximo de 0, melhor)
- **Eixo X:** Tempo (HH:MM:SS)
- **Cores da linha:**
  - **Verde:** Sinal excelente (≥ -50 dBm)
  - **Azul:** Sinal bom (-50 a -70 dBm)
  - **Laranja:** Sinal fraco (-70 a -80 dBm)
  - **Vermelho:** Sinal muito fraco (< -80 dBm)

### Qualidade do Sinal

| RSSI (dBm) | Qualidade | Descrição |
|------------|-----------|-----------|
| -30 a -50 | Excelente | Sinal muito forte |
| -50 a -60 | Muito Bom | Sinal forte |
| -60 a -70 | Bom | Sinal adequado |
| -70 a -80 | Fraco | Sinal limitado |
| -80 a -90 | Muito Fraco | Conexão instável |
| < -90 | Crítico | Desconexão iminente |

## Teste da Gaiola de Faraday

### Objetivo
Demonstrar o bloqueio de sinal WiFi quando o ESP32 é colocado dentro de um elevador (que funciona como uma Gaiola de Faraday).

### Comportamento Esperado

**Dentro do Elevador (Gaiola de Faraday):**
- RSSI cai abaixo de -85 dBm
- Possível perda de conexão WiFi temporária
- Serial Monitor mostra: "WiFi desconectado! Reconectando..."
- Dashboard para de receber dados

**Fora do Elevador:**
- RSSI se recupera gradualmente
- Reconexão automática ao WiFi
- Dashboard volta a exibir dados em tempo real
- Gráfico mostra claramente o período de bloqueio

# Link do Vídeo:
https://youtube.com/shorts/cmHVrVXcS3c?feature=share
