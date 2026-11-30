#include "../include/game_state.h"
#include "../include/game_config.h"
#include "../include/level_manager.h"
#include <allegro5/allegro5.h>
#include <allegro5/allegro_font.h>
#include <allegro5/allegro_primitives.h>

void verification_game_state(GameContext* ctx, LevelState* lvl) {
    if (lvl->current_lives == 0)
        ctx->current_state = STATE_GAME_OVER;
}

void level_complete_process_events(ALLEGRO_EVENT* event, GameContext* ctx, int* current_level, int* selected_option) {
    if (event->type == ALLEGRO_EVENT_KEY_DOWN) {
        if (event->keyboard.keycode == ALLEGRO_KEY_ESCAPE) {
            ctx->is_running = false;
            ctx->current_state = STATE_EXIT;
        }
        else if (event->keyboard.keycode == ALLEGRO_KEY_ENTER) {
            if (*selected_option == 1) {
                (*current_level)++;
                ctx->score++;

                if (*current_level < level_count)
                    ctx->current_state = STATE_PLAYING;
                else
                    ctx->current_state = STATE_GAME_WIN;
            }
            else if (*selected_option == 2)
                ctx->current_state = STATE_SELECTION;
            else if (*selected_option == 3)
                ctx->current_state = STATE_MENU;
        }
        else if (event->keyboard.keycode == ALLEGRO_KEY_UP) {
            if (*selected_option == 1)
                *selected_option = 3;
            else
                *selected_option -= 1;
        }
        else if (event->keyboard.keycode == ALLEGRO_KEY_DOWN) {
            if (*selected_option == 3)
                *selected_option = 1;
            else
                *selected_option += 1;
        }
    }
}

void menu_process_events(ALLEGRO_EVENT* event, GameContext* ctx, int* selected_option) {
    if (event->type == ALLEGRO_EVENT_KEY_DOWN) {
        if (event->keyboard.keycode == ALLEGRO_KEY_ESCAPE) {
            ctx->is_running = false;
            ctx->current_state = STATE_EXIT;
        }
        else if (event->keyboard.keycode == ALLEGRO_KEY_ENTER) {
            if(*selected_option == 1)
                ctx->current_state = STATE_SELECTION;
            else if (*selected_option == 2)
                ctx->current_state = STATE_TUTORIAL;
            else if(*selected_option == 3)
                ctx->current_state = STATE_EXIT;
        }
        else if (event->keyboard.keycode == ALLEGRO_KEY_UP) {
            if (*selected_option == 1)
                *selected_option = 3;
            else
                *selected_option -= 1;
        }
        else if (event->keyboard.keycode == ALLEGRO_KEY_DOWN) {
            if (*selected_option == 3)
                *selected_option = 1;
            else
                *selected_option += 1;
        }
    }
}

void tutorial_process_events(ALLEGRO_EVENT* event, GameContext* ctx) {
    if (event->type == ALLEGRO_EVENT_KEY_DOWN) {
        if (event->keyboard.keycode == ALLEGRO_KEY_ESCAPE) {
            ctx->current_state = STATE_MENU;
        }
        else if (event->keyboard.keycode == ALLEGRO_KEY_ENTER)
            ctx->current_state = STATE_SELECTION;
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

void game_over_process_events(ALLEGRO_EVENT* event, GameContext* ctx, LevelState* lvl, int* selected_option) {
    if (event->type == ALLEGRO_EVENT_KEY_DOWN) {
        if (event->keyboard.keycode == ALLEGRO_KEY_ESCAPE) {
            ctx->current_state = STATE_MENU;
            lvl->current_lives = LIVES;
            lvl->current_score = 0;
        }
        else if (event->keyboard.keycode == ALLEGRO_KEY_ENTER) {
            if (*selected_option == 1)
                ctx->current_state = STATE_PLAYING;
            else if (*selected_option == 2)
                ctx->current_state = STATE_SELECTION;
            else if (*selected_option == 3)
                ctx->current_state = STATE_MENU;
        }
        else if (event->keyboard.keycode == ALLEGRO_KEY_UP) {
            if (*selected_option == 1)
                *selected_option = 3;
            else
                *selected_option -= 1;
        }
        else if (event->keyboard.keycode == ALLEGRO_KEY_DOWN) {
            if (*selected_option == 3)
                *selected_option = 1;
            else
                *selected_option += 1;
        }
    }
}

void game_win_process_events(ALLEGRO_EVENT* event, GameContext* ctx, LevelState* lvl, int* selected_option) {
    if (event->type == ALLEGRO_EVENT_KEY_DOWN) {
        if (event->keyboard.keycode == ALLEGRO_KEY_ESCAPE) {
            ctx->current_state = STATE_MENU;
            lvl->current_lives = LIVES;
            lvl->current_score = 0;
        }
        else if (event->keyboard.keycode == ALLEGRO_KEY_ENTER) {
            if (*selected_option == 1)
                ctx->current_state = STATE_SELECTION;
            else if (*selected_option == 2)
                ctx->current_state = STATE_MENU;

        }
        else if (event->keyboard.keycode == ALLEGRO_KEY_UP) {
            if (*selected_option == 1)
                *selected_option = 2;
            else
                *selected_option -= 1;
        }
        else if (event->keyboard.keycode == ALLEGRO_KEY_DOWN) {
            if (*selected_option == 2)
                *selected_option = 1;
            else
                *selected_option += 1;
        }
    }
}

void menu_render(ALLEGRO_FONT* font_regular, ALLEGRO_FONT* font_bold, int select_option) {

    ALLEGRO_COLOR c_white = al_map_rgb(255, 255, 255);
    ALLEGRO_COLOR selected = al_map_rgb(235, 195, 55);

    ALLEGRO_COLOR color_start = (select_option == 1) ? selected : c_white;
    ALLEGRO_COLOR color_tutorial = (select_option == 2) ? selected : c_white;
    ALLEGRO_COLOR color_exit = (select_option == 3) ? selected : c_white;

    ALLEGRO_FONT* font_start = (select_option == 1) ? font_bold : font_regular;
    ALLEGRO_FONT* font_tutorial = (select_option == 2) ? font_bold : font_regular;
    ALLEGRO_FONT* font_exit = (select_option == 3) ? font_bold : font_regular;

    al_clear_to_color(al_map_rgb(20, 20, 30));
    al_draw_text(font_bold, al_map_rgb(255, 255, 255), SCREEN_WIDTH / 2, SCREEN_HEIGHT * 0.20, ALLEGRO_ALIGN_CENTER, "=== A LENDA DE ROBIN RÃ ===");
    al_draw_text(font_start, color_start, SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2 + 10, ALLEGRO_ALIGN_CENTER, "INICIAR JOGO");
    al_draw_text(font_tutorial, color_tutorial, SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2 + 40, ALLEGRO_ALIGN_CENTER, "INSTRUCOES DE JOGO");
    al_draw_text(font_exit, color_exit, SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2 + 70, ALLEGRO_ALIGN_CENTER, "SAIR DO JOGO");
}

void tutorial_render(ALLEGRO_BITMAP* background) {
    if (background == NULL)
        return;

    al_draw_scaled_bitmap(background,0.0f, 0.0f, al_get_bitmap_width(background), al_get_bitmap_height(background), 0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, 0);
}

void select_level_render(ALLEGRO_FONT* font, GameContext game_context) {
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

void game_over_render(ALLEGRO_FONT* font_regular, ALLEGRO_FONT* font_bold, int select_option) {

    ALLEGRO_COLOR c_white = al_map_rgb(255, 255, 255);
    ALLEGRO_COLOR selected = al_map_rgb(235, 195, 55);

    ALLEGRO_COLOR color_try_again = (select_option == 1) ? selected : c_white;
    ALLEGRO_COLOR color_selection = (select_option == 2) ? selected : c_white;
    ALLEGRO_COLOR color_menu = (select_option == 3) ? selected : c_white;

    ALLEGRO_FONT* font_try_again = (select_option == 1) ? font_bold : font_regular;
    ALLEGRO_FONT* font_selection = (select_option == 2) ? font_bold : font_regular;
    ALLEGRO_FONT* font_menu = (select_option == 3) ? font_bold : font_regular;

    al_clear_to_color(al_map_rgb(20, 20, 30));
    al_draw_text(font_bold, al_map_rgb(255, 255, 255), SCREEN_WIDTH / 2, SCREEN_HEIGHT * 0.20, ALLEGRO_ALIGN_CENTER, "=== GAME OVER ===");
    al_draw_text(font_try_again, color_try_again, SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2 + 10, ALLEGRO_ALIGN_CENTER, "Tentar Novamente");
    al_draw_text(font_selection, color_selection, SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2 + 40, ALLEGRO_ALIGN_CENTER, "Seleção");
    al_draw_text(font_menu, color_menu, SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2 + 70, ALLEGRO_ALIGN_CENTER, "Menu");
}

void level_complete_render(ALLEGRO_FONT* font_regular, ALLEGRO_FONT* font_bold, int select_option) {

    ALLEGRO_COLOR c_white = al_map_rgb(255, 255, 255);
    ALLEGRO_COLOR selected = al_map_rgb(235, 195, 55);

    ALLEGRO_COLOR color_next_level = (select_option == 1) ? selected : c_white;
    ALLEGRO_COLOR color_selection = (select_option == 2) ? selected : c_white;
    ALLEGRO_COLOR color_menu = (select_option == 3) ? selected : c_white;

    ALLEGRO_FONT* font_next_level = (select_option == 1) ? font_bold : font_regular;
    ALLEGRO_FONT* font_selection = (select_option == 2) ? font_bold : font_regular;
    ALLEGRO_FONT* font_menu = (select_option == 3) ? font_bold : font_regular;

    al_clear_to_color(al_map_rgb(20, 20, 30));
    al_draw_text(font_bold, al_map_rgb(255, 255, 255), SCREEN_WIDTH / 2, SCREEN_HEIGHT * 0.20, ALLEGRO_ALIGN_CENTER, "LEVEL COMPLETO!");
    al_draw_text(font_next_level, color_next_level, SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2 + 10, ALLEGRO_ALIGN_CENTER, "Proximo Nivel");
    al_draw_text(font_selection, color_selection, SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2 + 40, ALLEGRO_ALIGN_CENTER, "Seleção");
    al_draw_text(font_menu, color_menu, SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2 + 70, ALLEGRO_ALIGN_CENTER, "Menu");
}

void game_win_render(ALLEGRO_FONT* font_regular, ALLEGRO_FONT* font_bold, int select_option, int score) {


    ALLEGRO_COLOR c_white = al_map_rgb(255, 255, 255);
    ALLEGRO_COLOR selected = al_map_rgb(235, 195, 55);

    ALLEGRO_COLOR color_selection = (select_option == 1) ? selected : c_white;
    ALLEGRO_COLOR color_menu = (select_option == 2) ? selected : c_white;

    ALLEGRO_FONT* font_selection = (select_option == 1) ? font_bold : font_regular;
    ALLEGRO_FONT* font_menu = (select_option == 2) ? font_bold : font_regular;

    al_clear_to_color(al_map_rgb(20, 20, 30));
    al_draw_text(font_bold, al_map_rgb(255, 255, 255), SCREEN_WIDTH / 2, SCREEN_HEIGHT * 0.20, ALLEGRO_ALIGN_CENTER, "TODAS AS FASES CONCLUIDAS");
    al_draw_textf(font_bold, selected, SCREEN_WIDTH / 2, SCREEN_HEIGHT * 0.30, ALLEGRO_ALIGN_CENTER, "Alvos acertados: %d", score);
    al_draw_text(font_selection, color_selection, SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2 + 10, ALLEGRO_ALIGN_CENTER, "Seleção");
    al_draw_text(font_menu, color_menu, SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2 + 40, ALLEGRO_ALIGN_CENTER, "Menu");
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