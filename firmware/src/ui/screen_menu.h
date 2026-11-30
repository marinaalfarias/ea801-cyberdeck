#pragma once

enum MenuOpcao {
    MENU_ESCOLHA_NOME,
    MENU_NOVO_JOGO,
    MENU_SOBRE
};

void screen_menu_draw();
void screen_menu_set_opcao(MenuOpcao opcao);
void screen_menu_mover_opcao(int direcao);
MenuOpcao screen_menu_get_opcao();