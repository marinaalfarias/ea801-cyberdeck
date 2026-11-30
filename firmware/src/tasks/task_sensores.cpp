#include <Arduino.h>
#include "drivers/ldr.h"
#include "services/game_engine.h"

void taskSensores(void *pv) {
    for (;;) {
        // Lê o valor bruto do LDR (0 a 4095)
        int valor_ldr = ldr_get_value();
        
        // Verifica se está escuro com histerese e debounce
        bool escuro = ldr_is_dark(valor_ldr);
        
        // Imprime no Monitor Serial
        Serial.print("[LDR] Valor: ");
        Serial.print(valor_ldr);
        Serial.print(" | Escuro? ");
        Serial.println(escuro ? "SIM" : "NAO");
        
        // O sensor só controla o sono quando um jogo está ativo
        if (game_engine_status().estado != MENU) {
            game_engine_set_luz(escuro);
        }
        
        vTaskDelay(pdMS_TO_TICKS(500)); // Lê a cada 500 ms
    }
}