#include "../include/game_state.h"
#include "../include/game_config.h"
#include <allegro5/allegro5.h>
#include <allegro5/allegro_font.h>
#include <allegro5/allegro_primitives.h>

void verification_game_state(GameContext* ctx, LevelState* lvl) {
    if (lvl->current_lives == 0)
        ctx->current_state = STATE_GAME_OVER;
}

void menu_process_events(ALLEGRO_EVENT* event, GameContext* ctx) {
    if (event->type == ALLEGRO_EVENT_KEY_DOWN) {
        if (event->keyboard.keycode == ALLEGRO_KEY_ESCAPE) {
            ctx->is_running = false;
            ctx->current_state = STATE_EXIT;
        }
        else if (event->keyboard.keycode == ALLEGRO_KEY_ENTER) {
            ctx->current_state = STATE_SELECTION;
        }
    }
}

void selection_process_events(ALLEGRO_EVENT* event, GameContext* ctx) {
    if (event->type == ALLEGRO_EVENT_KEY_DOWN) {
        if (event->keyboard.keycode == ALLEGRO_KEY_ESCAPE) {
            ctx->current_state = STATE_MENU;
        }
        else if (event->keyboard.keycode == ALLEGRO_KEY_ENTER) {
            ctx->current_state = STATE_PLAYING;
        }
    }
}

void game_over_process_events(ALLEGRO_EVENT* event, GameContext* ctx, LevelState* lvl) {
    if (event->type == ALLEGRO_EVENT_KEY_DOWN) {
        if (event->keyboard.keycode == ALLEGRO_KEY_ESCAPE) {
            ctx->current_state = STATE_MENU;
            lvl->current_lives = LIVES;
            lvl->current_score = 0;
        }
        else if (event->keyboard.keycode == ALLEGRO_KEY_ENTER) {
            lvl->current_lives = LIVES;
            ctx->current_state = STATE_PLAYING;
        }
    }
}

void menu_render(ALLEGRO_FONT* font) {
    al_clear_to_color(al_map_rgb(20, 20, 30));
    al_draw_text(font, al_map_rgb(255, 255, 255), SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2 - 20, ALLEGRO_ALIGN_CENTER, "=== A LENDA DE ROBIN RÃ ===");
    al_draw_text(font, al_map_rgb(240, 200, 20), SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2 + 10, ALLEGRO_ALIGN_CENTER, "Pressione [ENTER] para Iniciar");
    al_draw_text(font, al_map_rgb(80, 80, 80), SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2 + 30, ALLEGRO_ALIGN_CENTER, "Pressione [ESC] para Sair");
}

void select_level(ALLEGRO_FONT* font, GameContext game_context) {
    al_clear_to_color(al_map_rgb(20, 20, 30));
    al_draw_text(font, al_map_rgb(255, 255, 255), SCREEN_WIDTH / 2, 20, ALLEGRO_ALIGN_CENTER, "=== TELA DE SELEÇÃO ===");
    al_draw_textf(font, al_map_rgb(255, 255, 255), 20, 20, ALLEGRO_ALIGN_LEFT, "PONTUAÇÃO : %d", game_context.score);

    ALLEGRO_COLOR color_free = al_map_rgb(255, 255, 255);
    ALLEGRO_COLOR color_blocked = al_map_rgb(90, 90, 100);
    ALLEGRO_COLOR color;

    int rect_width = SCREEN_WIDTH / 4;   
    int rect_height = SCREEN_HEIGHT / 4;  

    int y_high = 150;

    int x1 = 50;
    int x2 = (SCREEN_WIDTH / 2) - (rect_width / 2);
    int x3 = SCREEN_WIDTH - rect_width - 50;

    al_draw_text(font, color_free, x1 + rect_width / 2, y_high - 30, ALLEGRO_ALIGN_CENTER, "LINEAR");
    al_draw_rectangle(x1, y_high, x1 + rect_width, y_high + rect_height, color_free, 2);

    color = (game_context.score >= 1) ? color_free : color_blocked;
    al_draw_text(font, color, x2 + rect_width / 2, y_high - 30, ALLEGRO_ALIGN_CENTER, "QUADRATICA");
    al_draw_rectangle(x2, y_high, x2 + rect_width, y_high + rect_height, color, 2);

    color = (game_context.score >= 2) ? color_free : color_blocked;
    al_draw_text(font, color, x3 + rect_width / 2, y_high - 30, ALLEGRO_ALIGN_CENTER, "EXPONENCIAL");
    al_draw_rectangle(x3, y_high, x3 + rect_width, y_high + rect_height, color, 2);

    int y_down = (SCREEN_HEIGHT / 2) + 100;

    color = (game_context.score >= 3) ? color_free : color_blocked;
    al_draw_text(font, color, x1 + rect_width / 2, y_down - 30, ALLEGRO_ALIGN_CENTER, "LOGARITMICA");
    al_draw_rectangle(x1, y_down, x1 + rect_width, y_down + rect_height, color, 2);

    color = (game_context.score >= 4) ? color_free : color_blocked;
    al_draw_text(font, color, x2 + rect_width / 2, y_down - 30, ALLEGRO_ALIGN_CENTER, "SENOIDAL");
    al_draw_rectangle(x2, y_down, x2 + rect_width, y_down + rect_height, color, 2);

    color = (game_context.score >= 5) ? color_free : color_blocked;
    al_draw_text(font, color, x3 + rect_width / 2, y_down - 30, ALLEGRO_ALIGN_CENTER, "BOSS");
    al_draw_rectangle(x3, y_down, x3 + rect_width, y_down + rect_height, color, 2);
}

void game_over_render(ALLEGRO_FONT* font) {
    al_clear_to_color(al_map_rgb(20, 20, 30));
    al_draw_text(font, al_map_rgb(255, 20, 20), SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2 - 20, ALLEGRO_ALIGN_CENTER, "=== GAME OVER ===");
    al_draw_text(font, al_map_rgb(240, 200, 20), SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2 + 10, ALLEGRO_ALIGN_CENTER, "Pressione [ENTER] para Tentar a Fase de Novo");
    al_draw_text(font, al_map_rgb(80, 80, 80), SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2 + 30, ALLEGRO_ALIGN_CENTER, "Pressione [ESC] para Voltar ao Menu");
}

void game_win_render(ALLEGRO_FONT* font, int score) {
    al_clear_to_color(al_map_rgb(20, 20, 30));
    al_draw_text(font, al_map_rgb(100, 220, 110), SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2 - 20, ALLEGRO_ALIGN_CENTER, "TODAS AS FASES CONCLUIDAS");
    al_draw_textf(font, al_map_rgb(255, 255, 255), SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2, ALLEGRO_ALIGN_CENTER, "Alvos acertados: %d", score);
    al_draw_text(font, al_map_rgb(240, 200, 20), SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2 + 25, ALLEGRO_ALIGN_CENTER, "[ENTER] Jogar novamente   [ESC] Voltar ao menu");
}

//estou supondo que cada fase dará 3 de score para o player
LevelContext verificate_click(float mouse_x, float mouse_y, int player_score) {
    int rect_width = SCREEN_WIDTH / 4;
    int rect_height = SCREEN_HEIGHT / 4;
    int x1 = 50;
    int x2 = (SCREEN_WIDTH / 2) - (rect_width / 2);
    int x3 = SCREEN_WIDTH - rect_width - 50;
    int y_high = 150;
    int y_down = (SCREEN_HEIGHT / 2) + 100;
    LevelContext function_type;

    //retorna sem verificar pq é a primeira fase
    if ((mouse_x > x1 && mouse_x < (x1 + rect_width)) && (mouse_y > y_high && mouse_y < (y_high + rect_height)))
        return LINEAR;
    if ((mouse_x > x2 && mouse_x < (x2 + rect_width)) && (mouse_y > y_high && mouse_y < (y_high + rect_height))) {
        function_type = (player_score >= 1) ? QUADRATIC : NONE; return function_type;
    }
    if ((mouse_x > x3 && mouse_x < (x3 + rect_width)) && (mouse_y > y_high && mouse_y < (y_high + rect_height))) {
        function_type = (player_score >= 2) ? EXPONENTIAL : NONE; return function_type;
    }
    if ((mouse_x > x1 && mouse_x < (x1 + rect_width)) && (mouse_y > y_down && mouse_y < (y_down + rect_height))) {
        function_type = (player_score >= 3) ? LOGARITHMIC : NONE; return function_type;
    }
    if ((mouse_x > x2 && mouse_x < (x2 + rect_width)) && (mouse_y > y_down && mouse_y < (y_down + rect_height))) {

        function_type = (player_score >= 4) ? SINUSOIDAL : NONE; return function_type;
    }
    if ((mouse_x > x3 && mouse_x < (x3 + rect_width)) && (mouse_y > y_down && mouse_y < (y_down + rect_height))) {
        function_type = (player_score >= 5) ? BOSS : NONE; return function_type;
    }
    return NONE;
}