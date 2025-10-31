import paho.mqtt.publish as publish
import time

# --- Configurações do Broker MQTT ---
# Use o mesmo endereço que você colocou no código do ESP32
MQTT_BROKER = "broker.hivemq.com" 
MQTT_PORT = 1883 

# --- Tópicos de Comando (Exatamente como estão no código ESP32) ---
TOPIC_LED1 = "teste/sala/led1/comando"
TOPIC_LED2 = "test/sala/led2/comando"

# --- Comandos Válidos ---
# O ESP32 foi programado para responder a "ligar", "desligar", "on", "off", "1", ou "0"
COMANDOS_VALIDOS = ["ligar", "desligar", "on", "off", "1", "0"]

def enviar_comando(topico, comando):
    """
    Conecta ao broker MQTT e publica a mensagem no tópico especificado.
    """
    try:
        publish.single(
            topico, 
            payload=comando, 
            hostname=MQTT_BROKER, 
            port=MQTT_PORT, 
            qos=0  # Quality of Service 0: 'At most once' (mais rápido e suficiente para ligar/desligar)
        )
        print(f"✅ Comando '{comando}' enviado com sucesso para o tópico: {topico}")
    except Exception as e:
        print(f"❌ Erro ao enviar a mensagem MQTT: {e}")
        print("Certifique-se de que o Broker MQTT está em execução e acessível.")

def main():
    """
    Função principal para interagir com o usuário e enviar comandos.
    """
    print("--- Controlador de LEDs ESP32 via MQTT ---")

    # 1. Escolhe o LED
    while True:
        led_escolhido = input("\nQual LED você quer controlar? (1 ou 2, ou 's' para sair): ").strip().lower()
        if led_escolhido == 's':
            print("Saindo do controlador.")
            return

        if led_escolhido == '1':
            topico = TOPIC_LED1
            break
        elif led_escolhido == '2':
            topico = TOPIC_LED2
            break
        else:
            print("Opção inválida. Digite '1' ou '2'.")

    # 2. Escolhe o Comando
    while True:
        print(f"\nComandos válidos: {COMANDOS_VALIDOS}")
        comando = input(f"Digite o comando para o LED {led_escolhido} (ex: ligar, off, 1): ").strip().lower()
        
        if comando in COMANDOS_VALIDOS:
            break
        else:
            print("Comando inválido. Por favor, use um dos comandos listados.")

    # 3. Envia o Comando
    enviar_comando(topico, comando)

if __name__ == "__main__":
    main()