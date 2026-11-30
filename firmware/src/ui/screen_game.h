#pragma once
#include "services/game_engine.h"

// Funções que já existiam
void screen_game_draw(EstadoCriatura estado); // Mantenha se ainda for usada

// Novas funções
void screen_game_draw_image(EstadoCriatura estado);
void screen_status_draw();
void screen_game_move_action(int direction);
void screen_game_confirm_action();
void screen_game_draw_game_over();
// void screen_menu_draw();
// void screen_menu_set_opcao(int opcao);