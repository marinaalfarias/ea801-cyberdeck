#include "game_engine.h"
#include "config.h"
#include <Arduino.h>
#include <string.h>

static StatusCriatura st;
static char nome_criatura[9] = "TAMA";
static EstadoCriatura estado_antes_de_dormir = NORMAL;

void game_engine_init() {
    st.estado = MENU;
    st.fome = FOME_MAX;
    st.felicidade = FELICIDADE_MAX;
    st.energia = ENERGIA_MAX;
    st.idade_s = 0;
}

void game_engine_tick() {
    st.idade_s++;
    if (st.estado == MENU || st.estado == MORTO) return;

    if (st.estado != MORTO) {
        if (st.estado == DORMINDO) {
            // Dormindo: energia recarrega, fome cai pela metade
            st.energia = min(ENERGIA_MAX, st.energia + ENERGIA_RECARGA_POR_TICK);
            st.fome = max(0, st.fome - (FOME_DECAY_POR_TICK / 2));
        } else {
            // Acordado: energia e fome decaem normalmente
            st.energia = max(0, st.energia - ENERGIA_DECAY_POR_TICK);
            st.fome = max(0, st.fome - FOME_DECAY_POR_TICK);
        }
    }

    if (st.fome == 0 || st.energia == 0) {
        st.estado = MORTO;
        return; // não faz mais nada
    }

    if (st.estado == OVO && st.idade_s > 3) {
        st.estado = CHOCANDO;
    }
    else if (st.estado == CHOCANDO && st.idade_s > 10) {
        st.estado = NORMAL;
    }

    bool estado_de_vida = (st.estado == NORMAL || st.estado == TRISTE || st.estado == FELIZ || st.estado == BRAVO);
    
    if (estado_de_vida) {
        if (st.fome < 15) {
            st.estado = BRAVO;
        }
        else if (st.fome < 30) {
            st.estado = TRISTE;
        }
        else if (st.fome > 70) {
            st.estado = FELIZ;
        }
        else {
            st.estado = NORMAL;
        }
    }
}

StatusCriatura& game_engine_status() { return st; }

void game_engine_alimentar() { 
    st.fome = min(FOME_MAX, st.fome + 20); 
}
void game_engine_brincar() { 
    st.felicidade = min(FELICIDADE_MAX, st.felicidade + 15); 
}
void game_engine_banhar() {
    if (st.estado == MENU || st.estado == MORTO) return;

    st.energia = min(ENERGIA_MAX, st.energia + 10);
    st.fome = max(0, st.fome - 5);
}
void game_engine_sacudir(){
    st.felicidade = max(0, st.felicidade - 10); 
}
volatile bool tela_precisa_atualizar = false;
void game_engine_recarregar() {
    if (st.estado != MORTO) {
        st.energia = min(ENERGIA_MAX, st.energia + 20);
        tela_precisa_atualizar = true;
    }
}

void game_engine_set_luz(bool escuro) {
    if (st.estado == MENU || st.estado == MORTO) return; // Menu e criatura morta não mudam com o LDR

    if (escuro && st.estado != DORMINDO) {
        if (st.estado == OVO || st.estado == CHOCANDO) return;

        estado_antes_de_dormir = st.estado;
        st.estado = DORMINDO;
    } 
    else if (!escuro && st.estado == DORMINDO) {
        st.estado = estado_antes_de_dormir;
    }
}

void game_engine_iniciar_jogo() {
    st.estado = OVO;
    st.fome = FOME_MAX;
    st.felicidade = FELICIDADE_MAX;
    st.energia = ENERGIA_MAX;
    st.idade_s = 0;
}

void game_engine_set_nome(const char* nome) {
    strncpy(nome_criatura, nome, sizeof(nome_criatura) - 1);
    nome_criatura[sizeof(nome_criatura) - 1] = '\0';
}

const char* game_engine_get_nome() {
    return nome_criatura;
}

void game_engine_voltar_menu() {
    st.estado = MENU;
}