#include "screen_name.h"
#include "drivers/display.h"
#include <Adafruit_GFX.h>
#include <Adafruit_ST7735.h>

namespace {
const int MAX_NOME = 8;
const int OPCOES_LETRA = 27;

char nome[MAX_NOME + 1] = "";
int tamanho_nome = 0;
int letra_selecionada = 1;
}

void screen_name_begin() {
    nome[0] = '\0';
    tamanho_nome = 0;
    letra_selecionada = 1;
    screen_name_draw();
}

void screen_name_draw() {
    Adafruit_ST7735& tft = display_get();

    tft.fillScreen(0x958F);
    tft.setTextColor(ST77XX_BLACK);
    tft.setTextSize(1);
    tft.setCursor(5, 20);
    tft.print("Escolha um nome:");
    tft.setCursor(5, 30);
    tft.print("Nome: ");
    tft.print(nome);
    if (tamanho_nome < MAX_NOME) {
        tft.print("_");
    }

    tft.setCursor(5, 55);
    tft.print("Letra: ");
    if (letra_selecionada == 0) {
        tft.print("FIM");
    } else {
        tft.print(static_cast<char>('A' + letra_selecionada - 1));
    }

    tft.setCursor(5, 800);
    tft.print("Cima/Baixo: trocar");
    tft.setCursor(5, 95);
    tft.print("Meio: adicionar");
    tft.setCursor(5, 115);
    tft.print("FIM: salvar nome");
}

void screen_name_mover_letra(int direcao) {
    letra_selecionada = (letra_selecionada + direcao + OPCOES_LETRA) % OPCOES_LETRA;
    screen_name_draw();
}

ScreenNameResult screen_name_confirmar() {
    if (letra_selecionada == 0) {
        return tamanho_nome == 0 ? SCREEN_NAME_CANCELLED : SCREEN_NAME_CONFIRMED;
    }

    if (tamanho_nome >= MAX_NOME) {
        return SCREEN_NAME_CONFIRMED;
    }

    nome[tamanho_nome++] = static_cast<char>('A' + letra_selecionada - 1);
    nome[tamanho_nome] = '\0';

    if (tamanho_nome == MAX_NOME) {
        return SCREEN_NAME_CONFIRMED;
    }

    letra_selecionada = 1;
    screen_name_draw();
    return SCREEN_NAME_CONTINUE;
}

const char* screen_name_get() {
    return nome;
}
