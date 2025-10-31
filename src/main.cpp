#include <WiFi.h>
#include <PubSubClient.h>

// --- Configurações da sua Rede Wi-Fi ---
const char* ssid = "Redmi 13C";
const char* password = "Echidna12";

// --- Configurações do Broker MQTT ---
const char* mqtt_server = "broker.hivemq.com"; // Ex: "test.mosquitto.org" ou um IP local
const int mqtt_port = 1883; // Porta padrão
const char* mqtt_client_id = "ESP32_Dual_LED_Controller"; // ID único para o cliente MQTT

// --- Tópicos MQTT ---
// O ESP32 irá ESCUTAR (subscribir) nestes tópicos para receber comandos
const char* mqtt_topic_led1 = "teste/sala/led1/comando";
const char* mqtt_topic_led2 = "test/sala/led2/comando";

// --- Configuração dos Pinos dos LEDs ---
const int LED_PIN_1 = 32;  // GPIO 2 (Geralmente tem o LED onboard)
const int LED_PIN_2 = 33;  // GPIO 4 (Escolha outro pino disponível, como 16, 17, 18, 19, 21, etc.)

// Cria instâncias
WiFiClient espClient;
PubSubClient client(espClient);

// --- Funções Auxiliares ---

// Conecta ao Wi-Fi
void setup_wifi() {
  delay(10);
  Serial.println();
  Serial.print("Conectando-se a ");
  Serial.println(ssid);

  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("");
  Serial.println("WiFi conectado!");
  Serial.print("Endereço IP: ");
  Serial.println(WiFi.localIP());
}

// Reconecta ao Broker MQTT
void reconnect() {
  // Loop até que esteja reconectado
  while (!client.connected()) {
    Serial.print("Tentando conexão MQTT...");
    // Tenta conectar
    if (client.connect(mqtt_client_id)) {
      Serial.println("conectado");
      // Uma vez conectado, subscreve aos tópicos de controle
      client.subscribe(mqtt_topic_led1);
      client.subscribe(mqtt_topic_led2);
      Serial.print("Subscrito em: "); Serial.println(mqtt_topic_led1);
      Serial.print("Subscrito em: "); Serial.println(mqtt_topic_led2);
    } else {
      Serial.print("falhou, rc=");
      Serial.print(client.state());
      Serial.println(" tentando novamente em 5 segundos");
      // Espera 5 segundos antes de tentar novamente
      delay(5000);
    }
  }
}

// Função de Callback para processar mensagens MQTT
void callback(char* topic, byte* payload, unsigned int length) {
  Serial.print("Mensagem recebida no tópico [");
  Serial.print(topic);
  Serial.print("]: ");
  
  // Converte o payload (byte array) em String
  String messageTemp;
  for (int i = 0; i < length; i++) {
    messageTemp += (char)payload[i];
  }
  Serial.println(messageTemp);

  // --- Lógica de Controle dos LEDs ---

  // LED 1
  if (String(topic) == mqtt_topic_led1) {
    if (messageTemp == "ligar" || messageTemp == "on" || messageTemp == "1") {
      digitalWrite(LED_PIN_1, HIGH);
      Serial.println("-> LED 1 LIGADO");
    } else if (messageTemp == "desligar" || messageTemp == "off" || messageTemp == "0") {
      digitalWrite(LED_PIN_1, LOW);
      Serial.println("-> LED 1 DESLIGADO");
    }
  } 
  // LED 2
  else if (String(topic) == mqtt_topic_led2) {
    if (messageTemp == "ligar" || messageTemp == "on" || messageTemp == "1") {
      digitalWrite(LED_PIN_2, HIGH);
      Serial.println("-> LED 2 LIGADO");
    } else if (messageTemp == "desligar" || messageTemp == "off" || messageTemp == "0") {
      digitalWrite(LED_PIN_2, LOW);
      Serial.println("-> LED 2 DESLIGADO");
    }
  }
}

// --- Setup ---
void setup() {
  Serial.begin(9600);
  
  // Configura os pinos dos LEDs como saída e inicia desligados
  pinMode(LED_PIN_1, OUTPUT);
  pinMode(LED_PIN_2, OUTPUT);
  digitalWrite(LED_PIN_1, LOW);
  digitalWrite(LED_PIN_2, LOW);

  // Inicia conexão Wi-Fi
  setup_wifi();
  
  // Configura o Broker MQTT e a função de callback
  client.setServer(mqtt_server, mqtt_port);
  client.setCallback(callback);
}

// --- Loop Principal ---
void loop() {
  // Garante que a conexão MQTT esteja ativa
  if (!client.connected()) {
    reconnect();
  }
  
  // Mantém a comunicação MQTT
  client.loop();
  
  // Você pode adicionar outras tarefas aqui, como leitura de sensores
  delay(10); 
}