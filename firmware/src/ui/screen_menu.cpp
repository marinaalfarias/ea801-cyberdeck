#include "ui/screen_menu.h"
#include "drivers/display.h"
#include <Adafruit_GFX.h>
#include <Adafruit_ST7735.h>

static MenuOpcao opcao_menu = MENU_NOVO_JOGO;

void screen_menu_draw() {
    Adafruit_ST7735& tft = display_get();

    tft.fillScreen(0x958F);
    tft.setTextColor(ST77XX_BLACK);

    tft.setTextSize(2);
    tft.setCursor(3, 30);
    tft.print("Tamagotchi");

    screen_menu_set_opcao(opcao_menu);
}

void screen_menu_set_opcao(MenuOpcao opcao) {
    opcao_menu = opcao;

    Adafruit_ST7735& tft = display_get();
    tft.fillRect(0, 65, 128, 95, 0x958F);
    tft.setTextColor(ST77XX_BLACK);
    tft.setTextSize(1);

    const char* opcoes[] = {"Escolha um Nome", "Novo Jogo", "Sobre"};
    for (int i = MENU_ESCOLHA_NOME; i <= MENU_SOBRE; i++) {
        tft.setCursor(10, 70 + i * 15);
        tft.print(i == opcao_menu ? "> " : "  ");
        tft.print(opcoes[i]);
    }
}

void screen_menu_mover_opcao(int direcao) {
    const int quantidade_opcoes = MENU_SOBRE + 1;
    int indice = static_cast<int>(opcao_menu) + direcao;

    if (indice < 0) {
        indice = quantidade_opcoes - 1;
    } else if (indice >= quantidade_opcoes) {
        indice = 0;
    }

    screen_menu_set_opcao(static_cast<MenuOpcao>(indice));
}

MenuOpcao screen_menu_get_opcao() {
    return opcao_menu;
}