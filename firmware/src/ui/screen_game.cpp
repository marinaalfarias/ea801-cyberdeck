#include "screen_game.h"
#include "ui/upper_frame.h" 
#include "ui/lower_frame.h"
#include "services/game_engine.h"
#include "drivers/display.h"
#include "drivers/buzzer.h"
#include <Adafruit_GFX.h>
#include <Adafruit_ST7735.h>

namespace {
const int LOWER_ICON_COUNT = 3;
const int LOWER_ICON_Y = 160 - LOWER_FRAME_HEIGHT;
const int lower_icon_x[LOWER_ICON_COUNT] = {0, 43, 86};
int selected_action = 0;
bool action_confirmed = false;
int previous_selected_action = -1;
bool previous_action_confirmed = false;
bool lower_frame_drawn = false;

void draw_lower_frame() {
    Adafruit_ST7735& tft = display_get();
    const uint16_t* icons[LOWER_ICON_COUNT] = {musica, comida, banho};

    if (!lower_frame_drawn) {
        tft.fillRect(0, LOWER_ICON_Y, 128, LOWER_FRAME_HEIGHT, 0x958F);
        for (int i = 0; i < LOWER_ICON_COUNT; i++) {
            tft.drawRGBBitmap(
                lower_icon_x[i], LOWER_ICON_Y, icons[i],
                LOWER_FRAME_WIDTH, LOWER_FRAME_HEIGHT
            );
        }
        lower_frame_drawn = true;
    } else if (previous_selected_action != selected_action ||
               previous_action_confirmed != action_confirmed) {
        tft.drawRGBBitmap(
            lower_icon_x[previous_selected_action], LOWER_ICON_Y,
            icons[previous_selected_action],
            LOWER_FRAME_WIDTH, LOWER_FRAME_HEIGHT
        );
    }

    const uint16_t selection_color = action_confirmed ? ST77XX_GREEN : ST77XX_YELLOW;
    tft.drawRect(
        lower_icon_x[selected_action], LOWER_ICON_Y,
        LOWER_FRAME_WIDTH, LOWER_FRAME_HEIGHT, selection_color
    );
    previous_selected_action = selected_action;
    previous_action_confirmed = action_confirmed;
}
}

void draw_upper_frame(EstadoCriatura estado) {
    Adafruit_ST7735& tft = display_get();
    
    switch (estado) {
        case OVO:
            tft.drawRGBBitmap(0, 0, ovo, UPPER_FRAME_WIDTH, UPPER_FRAME_HEIGHT);
            break;
        case CHOCANDO:
            tft.drawRGBBitmap(0, 0, ovo_chocando, UPPER_FRAME_WIDTH, UPPER_FRAME_HEIGHT);
            break;
        case NORMAL:        
            tft.drawRGBBitmap(0, 0, normal, UPPER_FRAME_WIDTH, UPPER_FRAME_HEIGHT);
            break;
        case TRISTE:
            tft.drawRGBBitmap(0, 0, triste, UPPER_FRAME_WIDTH, UPPER_FRAME_HEIGHT);
            break;
        case DORMINDO:
            tft.drawRGBBitmap(0, 0, dormindo, UPPER_FRAME_WIDTH, UPPER_FRAME_HEIGHT);
            break;
        case FELIZ:
            tft.drawRGBBitmap(0, 0, super_feliz, UPPER_FRAME_WIDTH, UPPER_FRAME_HEIGHT);
            break;
        case BRAVO:
            tft.drawRGBBitmap(0, 0, bravo, UPPER_FRAME_WIDTH, UPPER_FRAME_HEIGHT);
            break;
        case MORTO:
            tft.drawRGBBitmap(0, 0, morto, UPPER_FRAME_WIDTH, UPPER_FRAME_HEIGHT);
            break;
        default:
            tft.fillRect(0, 0, UPPER_FRAME_WIDTH, UPPER_FRAME_HEIGHT, ST77XX_RED); // Cor de erro
            break;
    }
}

void screen_game_draw(EstadoCriatura estado) {
    Adafruit_ST7735& tft = display_get();
    StatusCriatura st = game_engine_status();
    
    // 1. Limpa somente a área do texto, abaixo do upper frame
    tft.fillRect(0, UPPER_FRAME_HEIGHT, 128, LOWER_ICON_Y - UPPER_FRAME_HEIGHT, 0x958F);
    
    // 2. Desenha a imagem do bichinho na parte de cima
    draw_upper_frame(estado);
    
    // 3. Desenha os textos dos status
    tft.setTextColor(ST77XX_BLACK);
    tft.setTextSize(1);
    
    // Nome
    tft.setCursor(5, UPPER_FRAME_HEIGHT);
    tft.print(game_engine_get_nome());

    // Fome
    tft.setCursor(5, 95);
    tft.print("Fome: ");
    tft.print(st.fome);
    tft.print("/100");
    
    // Felicidade
    tft.setCursor(5, 107);
    tft.print("Energia: ");
    tft.print(st.energia);
    tft.print("/100");

    draw_lower_frame();
}

// Desenha APENAS a imagem de cima (lento, mas só quando o estado muda)
void screen_game_draw_image(EstadoCriatura estado) {
    Adafruit_ST7735& tft = display_get();
    tft.fillRect(0, 0, UPPER_FRAME_WIDTH, UPPER_FRAME_HEIGHT, 0x958F);
    draw_upper_frame(estado);
    draw_lower_frame();
}

// Desenha APENAS os textos de baixo (rápido, quando os valores mudam)
void screen_status_draw() {
    Adafruit_ST7735& tft = display_get();
    StatusCriatura st = game_engine_status();
    
    tft.fillRect(
        0, UPPER_FRAME_HEIGHT, 128,
        LOWER_ICON_Y - UPPER_FRAME_HEIGHT, 0x958F
    );
    
    tft.setTextColor(ST77XX_BLACK);
    tft.setTextSize(1);
    
    tft.setCursor(5, UPPER_FRAME_HEIGHT);
    tft.print(game_engine_get_nome());
    tft.print("                ");

    tft.setCursor(5, 92);
    tft.print("Fome:        "); tft.print(st.fome); tft.print("/100");
    
    tft.setCursor(5, 104);
    tft.print("Energia:     "); tft.print(st.energia); tft.print("/100");

}

void screen_game_draw_game_over() {
    Adafruit_ST7735& tft = display_get();

    lower_frame_drawn = false;
    selected_action = 0;
    action_confirmed = false;
    previous_selected_action = -1;
    previous_action_confirmed = false;

    tft.fillScreen(0x958F);
    tft.drawRGBBitmap(0, 0, morto, UPPER_FRAME_WIDTH, UPPER_FRAME_HEIGHT);

    tft.setTextColor(ST77XX_BLACK);
    tft.setTextSize(1);
    tft.setCursor(10, 92);
    tft.print(game_engine_get_nome());
    tft.print(" morreu");

    tft.setCursor(8, 120);
    tft.print("> Voltar ao Menu");
}

void screen_game_move_action(int direction) {
    selected_action = (selected_action + direction + LOWER_ICON_COUNT) % LOWER_ICON_COUNT;
    action_confirmed = false;
    draw_lower_frame();
}

void screen_game_confirm_action() {
    action_confirmed = true;
    draw_lower_frame();

    if (selected_action == 0) {
        screen_game_draw_image(FELIZ);
        som_musica();
        screen_game_draw_image(game_engine_status().estado);
        game_engine_brincar();
    } else if (selected_action == 1) {
        game_engine_alimentar();
    } else if (selected_action == 2) {
        game_engine_banhar();
    }
}

// void screen_menu_draw(){
//     Adafruit_ST7735& tft = display_get();
//     tft.fillScreen(0x958F); // fundo verde-sálvia
    
//     tft.setTextColor(ST77XX_BLACK);
//     tft.setTextSize(2);
//     tft.setCursor(20, 15);
//     tft.print("CyberDeck");
//     tft.setCursor(20, 35);
//     tft.print("Tama");
    
//     tft.setTextSize(1);
//     tft.setCursor(10, 70);
//     tft.print("> Iniciar");
//     tft.setCursor(10, 85);
//     tft.print("  Status");
//     tft.setCursor(10, 100);
//     tft.print("  Sobre");
// }

// void screen_menu_set_opcao(int opcao) {
//     opcao_menu = opcao;
//     Adafruit_ST7735& tft = display_get();
    
//     // Limpa só a área das opções
//     tft.fillRect(0, 60, 128, 60, 0x958F);
    
//     tft.setTextColor(ST77XX_BLACK);
//     tft.setTextSize(1);
    
//     const char* opcoes[] = {"Iniciar", "Status", "Sobre"};
//     for (int i = 0; i < 3; i++) {
//         tft.setCursor(10, 70 + i * 15);
//         tft.print(i == opcao ? "> " : "  ");
//         tft.print(opcoes[i]);
//     }
// }