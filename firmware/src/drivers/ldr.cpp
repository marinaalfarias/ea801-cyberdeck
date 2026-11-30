#include "ldr.h"
#include "pins.h"
#include <Arduino.h>

namespace {
const int LIMITE_ESCURO = 1900;
const int LEITURAS_PARA_MUDAR = 3;
bool estado_escuro = false;
int contador_escuro = 0;
int contador_claro = 0;
}

void ldr_init() {
    pinMode(PIN_LDR, INPUT);
    analogReadResolution(12); // Resolução de 12 bits (0-4095)
}

int ldr_get_value() {
    long soma = 0;
    for (int i = 0; i < 5; i++) {
        soma += analogRead(PIN_LDR);
        delayMicroseconds(500);
    }
    return static_cast<int>(soma / 5);
}

bool ldr_is_dark(int valor) {
    if (valor < LIMITE_ESCURO) {
        contador_escuro++;
        contador_claro = 0;
        if (contador_escuro >= LEITURAS_PARA_MUDAR) {
            estado_escuro = true;
        }
    } else {
        contador_claro++;
        contador_escuro = 0;
        if (contador_claro >= LEITURAS_PARA_MUDAR) {
            estado_escuro = false;
        }
    }

    return estado_escuro;
}