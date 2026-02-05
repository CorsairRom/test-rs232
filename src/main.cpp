/**
 * ESP32 RS232 Logger - Teltonika FMC650
 * Lee logs en modo texto y binario desde Serial2
 * Muestra todo en hexadecimal en Serial Monitor
 */

#include <Arduino.h>

#define RXD2 16
#define TXD2 17
#define LED_PIN 2

const bool INVERT_SERIAL = true; 

uint8_t buffer[4096]; 
uint16_t bufferIndex = 0;
unsigned long lastDataTime = 0;
unsigned long lastLedToggle = 0;
bool ledState = false;

void setup() {
    pinMode(LED_PIN, OUTPUT);
    digitalWrite(LED_PIN, LOW);
    
    Serial.begin(921600);
    delay(500);
    
    Serial2.setRxBufferSize(2048); 

    Serial2.begin(115200, SERIAL_8N1, RXD2, TXD2, INVERT_SERIAL);
    
    delay(500);
    
    Serial.println("\n========================================");
    Serial.println("ESP32 RS232 LOGGER - FMC650");
    Serial.println("========================================");
    Serial.printf("Config: %s logic, RxBuff: 2048\n", INVERT_SERIAL ? "INVERTED" : "NORMAL");
    Serial.println("Esperando datos...");
    Serial.println("========================================\n");
    
    // Test LED - parpadeo inicial
    for (int i = 0; i < 3; i++) {
        digitalWrite(LED_PIN, HIGH);
        delay(100);
        digitalWrite(LED_PIN, LOW);
        delay(100);
    }
}

void loop() {
    unsigned long now = millis();
    
    while (Serial2.available()) {
        if (bufferIndex < sizeof(buffer)) {
            buffer[bufferIndex++] = Serial2.read();
            lastDataTime = now;
        } else {
            break; 
        }
    }
    
    if (bufferIndex > 0 && (now - lastDataTime > 50)) {
        digitalWrite(LED_PIN, HIGH);
        lastLedToggle = now;
        ledState = true;
        
        // Mostrar datos en HEX
        Serial.print("\n[RX][");
        Serial.print(bufferIndex);
        Serial.print(" bytes][");
        Serial.print(now);
        Serial.println("ms]");
        
        Serial.println("--- HEX ---");
        for (uint16_t i = 0; i < bufferIndex; i++) {
            if (buffer[i] < 0x10) Serial.print("0");
            Serial.print(buffer[i], HEX);
            Serial.print(" ");
            // Salto de linea cada 32 bytes para ahorrar lineas
            if ((i + 1) % 32 == 0) Serial.println();
        }
        if (bufferIndex % 32 != 0) Serial.println();
        
        // Mostrar como ASCII
        Serial.println("--- ASCII ---");
        for (uint16_t i = 0; i < bufferIndex; i++) {
            uint8_t c = buffer[i];
            // Filtro ASCII simple
            if (c >= 32 && c < 127) {
                Serial.print((char)c);
            } else {
                Serial.print(".");
            }
        }
        Serial.println();
        // Separador mínimo
        Serial.println("--- END PKT ---");
        
        // Reiniciar buffer
        bufferIndex = 0;
    }
    
    // Apagar LED después de 50ms
    if (ledState && (now - lastLedToggle > 50)) {
        digitalWrite(LED_PIN, LOW);
        ledState = false;
    }
}
