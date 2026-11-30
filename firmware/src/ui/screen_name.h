#pragma once

enum ScreenNameResult {
    SCREEN_NAME_CONTINUE,
    SCREEN_NAME_CONFIRMED,
    SCREEN_NAME_CANCELLED
};

void screen_name_begin();
void screen_name_draw();
void screen_name_mover_letra(int direcao);
ScreenNameResult screen_name_confirmar();
const char* screen_name_get();
