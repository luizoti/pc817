

/**
* Blink
 *
 * Turns on an LED on for one second,
 * then off for one second, repeatedly.
 */
#include "Arduino.h"

// Definição dos pinos conforme o diagrama anterior
const int pinoSaida = 2;   // Conectado ao Pino 1 do PC817 (Anodo)
const int pinoLeitura = 4; // Conectado ao Pino 4 do PC817 (Coletor)

void setup() {
    Serial.begin(115200);

    // Configura o pino que envia o sinal para o PC817
    pinMode(pinoSaida, OUTPUT);

    // Configura o pino que lê o PC817
    // Usamos INPUT_PULLUP para garantir que o nível seja HIGH quando o PC817 estiver aberto
    pinMode(pinoLeitura, INPUT_PULLUP);

    Serial.println("--- Teste de Optoacoplador PC817 iniciado ---");
}

void loop() {
    // 1. Liga o LED interno do PC817
    digitalWrite(pinoSaida, HIGH);
    delay(100); // Pequena pausa para estabilizar

    // 2. Lê o estado do sensor
    // Como o PC817 inverte o sinal (conecta o pino ao GND),
    // se o LED está LIGADO, a leitura deve ser LOW (0).
    int estado = digitalRead(pinoLeitura);

    if (estado == LOW) {
        Serial.println("Status: PC817 ATIVADO (OK)");
    } else {
        Serial.println("Status: ERRO - PC817 não responde");
    }

    // 3. Desliga e espera um pouco para o próximo teste
    digitalWrite(pinoSaida, LOW);
    delay(1000);
}