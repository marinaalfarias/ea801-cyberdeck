#include <Arduino.h>
#include "drivers/buttons.h"
#include "services/game_engine.h"
#include "ui/screen_about.h"
#include "ui/screen_menu.h"
#include "ui/screen_name.h"
#include "ui/screen_game.h"

void taskInput(void *pv) {
    enum TelaMenu {
        TELA_MENU_PRINCIPAL,
        TELA_MENU_SOBRE,
        TELA_MENU_NOME
    };
    TelaMenu tela_atual = TELA_MENU_PRINCIPAL;

    for (;;) {
        StatusCriatura& st = game_engine_status();

        if (st.estado == MENU) {
            if (tela_atual == TELA_MENU_PRINCIPAL) {
                if (buttons_is_up_pressed()) {
                    screen_menu_mover_opcao(-1);
                }
                if (buttons_is_down_pressed()) {
                    screen_menu_mover_opcao(1);
                }
                if (buttons_is_middle_pressed()) {
                    switch (screen_menu_get_opcao()) {
                        case MENU_ESCOLHA_NOME:
                            tela_atual = TELA_MENU_NOME;
                            screen_name_begin();
                            break;
                        case MENU_NOVO_JOGO:
                            game_engine_set_nome("TAMA");
                            game_engine_iniciar_jogo();
                            break;
                        case MENU_SOBRE:
                            tela_atual = TELA_MENU_SOBRE;
                            screen_about_draw();
                            break;
                    }
                }
            } else if (tela_atual == TELA_MENU_SOBRE) {
                if (buttons_is_middle_pressed()) {
                    tela_atual = TELA_MENU_PRINCIPAL;
                    screen_menu_draw();
                }
            } else {
                if (buttons_is_up_pressed()) {
                    screen_name_mover_letra(-1);
                }
                if (buttons_is_down_pressed()) {
                    screen_name_mover_letra(1);
                }
                if (buttons_is_middle_pressed()) {
                    ScreenNameResult resultado = screen_name_confirmar();
                    if (resultado == SCREEN_NAME_CONFIRMED) {
                        game_engine_set_nome(screen_name_get());
                        game_engine_iniciar_jogo();
                        tela_atual = TELA_MENU_PRINCIPAL;
                    } else if (resultado == SCREEN_NAME_CANCELLED) {
                        tela_atual = TELA_MENU_PRINCIPAL;
                        screen_menu_draw();
                    }
                }
            }
        } else {
            if (st.estado == MORTO) {
                if (buttons_is_middle_pressed()) {
                    game_engine_voltar_menu();
                    tela_atual = TELA_MENU_PRINCIPAL;
                    screen_menu_draw();
                }
            } else {
                if (buttons_is_left_pressed()) {
                    screen_game_move_action(-1);
                }
                if (buttons_is_right_pressed()) {
                    screen_game_move_action(1);
                }
                if (buttons_is_middle_pressed()) {
                    screen_game_confirm_action();
                }
            }
        }
        vTaskDelay(pdMS_TO_TICKS(20));
    }
}