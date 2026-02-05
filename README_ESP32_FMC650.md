# Conexión Directa ESP32 a Teltonika FMC650 (Puerto LCD)

Este documento detalla la conexión física y consideraciones para la captura de datos desde un dispositivo Teltonika FMC650 utilizando un ESP32, sin el uso de convertidores de nivel RS232 (como el MAX3232).

## Concepto de Conexión

El objetivo es leer el flujo de datos que el FMC650 envía por su puerto destinado a LCD/Display. Según las especificaciones verificadas en este proyecto, los niveles de voltaje de este puerto específico son compatibles con la lógica del ESP32 (TTL 3.3V/5V tolerant), por lo que **no se requiere un conversor de niveles RS232 estándar (±12V)**.

### Diagrama de Pinout

| Señal FMC650 (Port LCD) | ESP32 GPIO | Descripción |
|-------------------------|------------|-------------|
| **TX** (Envía datos)    | **GPIO 16 (RX2)** | El ESP32 recibe lo que el FMC650 transmite. |
| **GND** (Tierra)        | **GND**    | **Crucial:** Las tierras deben estar unidas. |

**Nota:** No es necesario conectar el pin TX del ESP32 al RX del FMC650 si solo vamos a "escuchar" (sniffing) los datos para no interferir con el bus.

## Solución de Problemas de Datos "Basura" o Ilegibles

Si recibes datos hexadecimales sin sentido o caracteres extraños (garabatos), considera los siguientes puntos en el código y hardware:

### 1. Inversión de Lógica (Logic Inversion)
A veces, aunque el voltaje sea TTL (0-3.3V), la lógica puede estar invertida (Lógica negativa, donde 0V = 1 y 3.3V = 0), similar al estándar RS232 pero en bajos voltajes.
*   **Síntoma:** Recibes datos pero no tienen sentido.
*   **Solución:** Activar la inversión por software en el ESP32.
    ```cpp
    // El tercer parámetro 'true' invierte la lógica de la señal
    Serial2.begin(115200, SERIAL_8N1, RXD2, TXD2, true); 
    ```

### 2. Baud Rate Incorrecto
Verifica la configuración del FMC650. Aunque 115200 es común, el dispositivo podría estar configurado a 9600, 38400, etc.

### 3. Interferencia por Bloqueo del Código (Buffer Overflow)
El código actual imprime los datos en formato HEX extendido por el puerto Serial de depuración (USB).
*   **El Problema:** Imprimir `"AB "` (3 caracteres) toma 3 veces más tiempo que recibir el byte `0xAB`. Si los datos llegan continuos a 115200 baudios y tú imprimes a 115200, el buffer de entrada del ESP32 se llenará mientras el procesador está ocupado escribiendo en la pantalla, perdiendo bytes.
*   **La Solución:** 
    *   Aumentar la velocidad del puerto `Serial` (Monitor) a **921600** o superior.
    *   Aumentar el buffer de recepción por hardware del ESP32.

## Mejoras aplicadas al Código

Se ha actualizado el firmware (`src/main.cpp`) para incluir:
1.  **Mayor velocidad de Monitor:** 921600 baudios para evitar cuellos de botella al imprimir.
2.  **Buffer RX ampliado:** Se configura un buffer de 2048 bytes para `Serial2` para aguantar ráfagas de datos más largas.
3.  **Opción de Inversión:** Variable fácil de cambiar para probar lógica invertida.
