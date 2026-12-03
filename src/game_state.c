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

void level_complete_process_events(ALLEGRO_EVENT* event, GameContext* ctx, ALLEGRO_FONT* font, int* current_level, int* selected_option, float mouse_x, float mouse_y) {
    if (event->type == ALLEGRO_EVENT_KEY_DOWN) {
        if (event->keyboard.keycode == ALLEGRO_KEY_ESCAPE) {
            ctx->is_running = false;
            ctx->current_state = STATE_EXIT;
        }
        else if (event->keyboard.keycode == ALLEGRO_KEY_ENTER) {
            if (*selected_option == 1) {
                (*current_level)++;
                ctx->score++;

                if (*current_level < levels_count)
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
    if (event->type == ALLEGRO_EVENT_MOUSE_AXES || event->type == ALLEGRO_EVENT_MOUSE_BUTTON_DOWN) {
        mouse_x = event->mouse.x;
        mouse_y = event->mouse.y;

        float position_x = SCREEN_WIDTH / 2.0f;
        float text_next_level = SCREEN_HEIGHT / 2.0f + 10.0f;
        float text_selection = SCREEN_HEIGHT / 2.0f + 40.0f;
        float text_menu = SCREEN_HEIGHT / 2.0f + 70.0f;


        float width_next_level = al_get_text_width(font, "Proximo Nivel");
        float height_next_level = al_get_font_line_height(font);

        float width_selection = al_get_text_width(font, "Seleção");
        float height_selection = al_get_font_line_height(font);

        float width_menu = al_get_text_width(font, "Menu");
        float height_menu = al_get_font_line_height(font);

        bool clicked = (event->type == ALLEGRO_EVENT_MOUSE_BUTTON_DOWN && event->mouse.button == 1);

        if (mouse_x >= position_x - width_next_level / 2.0f && mouse_x <= position_x + width_next_level / 2.0f &&
            mouse_y >= text_next_level && mouse_y <= text_next_level + height_next_level) {
            *selected_option = 1;
            if (clicked) {
               (*current_level)++;
                ctx->score++;

                if (*current_level < levels_count)
                    ctx->current_state = STATE_PLAYING;
                else
                    ctx->current_state = STATE_GAME_WIN;
            }
        }
        else if (mouse_x >= position_x - width_selection / 2.0f && mouse_x <= position_x + width_selection / 2.0f &&
            mouse_y >= text_selection && mouse_y <= text_selection + height_selection) {
            *selected_option = 2;
            if (clicked) {
                ctx->current_state = STATE_SELECTION;
            }
        }
        else if (mouse_x >= position_x - width_menu / 2.0f && mouse_x <= position_x + width_menu / 2.0f &&
            mouse_y >= text_menu && mouse_y <= text_menu + height_menu) {
            *selected_option = 3;
            if (clicked) {
                ctx->current_state = STATE_MENU;
                ctx->is_running = false;
            }
        }
    }
}

void menu_process_events(ALLEGRO_EVENT* event, GameContext* ctx, ALLEGRO_FONT* font,  int* selected_option, float mouse_x, float mouse_y) {
    if (event->type == ALLEGRO_EVENT_KEY_DOWN) {
        if (event->keyboard.keycode == ALLEGRO_KEY_ESCAPE) {
            ctx->is_running = false;
            ctx->current_state = STATE_EXIT;
        }
        else if (event->keyboard.keycode == ALLEGRO_KEY_ENTER) {
            if (*selected_option == 1)
                ctx->current_state = STATE_SELECTION;
            else if (*selected_option == 2)
                ctx->current_state = STATE_TUTORIAL;
            else if (*selected_option == 3)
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
    if (event->type == ALLEGRO_EVENT_MOUSE_AXES || event->type == ALLEGRO_EVENT_MOUSE_BUTTON_DOWN) {
        mouse_x = event->mouse.x;
        mouse_y = event->mouse.y;

        float position_x = SCREEN_WIDTH / 2.0f;
        float text_int_y = SCREEN_HEIGHT / 2.0f + 10.0f;
        float text_tutorial_y = SCREEN_HEIGHT / 2.0f + 40.0f;
        float text_exit_y = SCREEN_HEIGHT / 2.0f + 70.0f;

        float width_init = al_get_text_width(font, "INICIAR JOGO");
        float height_init = al_get_font_line_height(font);

        float width_tutorial = al_get_text_width(font, "INSTRUCOES DE JOGO");
        float height_tutorial = al_get_font_line_height(font);

        float width_exit = al_get_text_width(font, "SAIR DO JOGO");
        float height_exit = al_get_font_line_height(font);

        bool clicked = (event->type == ALLEGRO_EVENT_MOUSE_BUTTON_DOWN && event->mouse.button == 1);

        if (mouse_x >= position_x - width_init / 2.0f && mouse_x <= position_x + width_init / 2.0f &&
            mouse_y >= text_int_y && mouse_y <= text_int_y + height_init) {
            *selected_option = 1;
            if (clicked) {
                ctx->current_state = STATE_SELECTION;
            }
        }
        else if (mouse_x >= position_x - width_tutorial / 2.0f && mouse_x <= position_x + width_tutorial / 2.0f &&
            mouse_y >= text_tutorial_y && mouse_y <= text_tutorial_y + height_tutorial) {
            *selected_option = 2;
            if (clicked) {
                ctx->current_state = STATE_TUTORIAL;
            }
        }
        else if (mouse_x >= position_x - width_exit / 2.0f && mouse_x <= position_x + width_exit / 2.0f &&
            mouse_y >= text_exit_y && mouse_y <= text_exit_y + height_exit) {
            *selected_option = 3;
            if (clicked) {
                ctx->current_state = STATE_EXIT;
                ctx->is_running = false;
            }
        }
    }
}

void tutorial_process_events(ALLEGRO_EVENT* event, GameContext* ctx) {
    if (event->type == ALLEGRO_EVENT_KEY_DOWN) {
        if (event->keyboard.keycode == ALLEGRO_KEY_ESCAPE || event->keyboard.keycode == ALLEGRO_KEY_ENTER) {
            ctx->current_state = STATE_MENU;
        }
    }
    else if (event->type == ALLEGRO_EVENT_MOUSE_BUTTON_DOWN && event->mouse.button == 1) {
        ctx->current_state = STATE_MENU;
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

void game_over_process_events(ALLEGRO_EVENT* event, GameContext* ctx, LevelState* lvl, ALLEGRO_FONT* font, int* selected_option, float mouse_x, float mouse_y) {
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
    }    if (event->type == ALLEGRO_EVENT_MOUSE_AXES || event->type == ALLEGRO_EVENT_MOUSE_BUTTON_DOWN) {
        mouse_x = event->mouse.x;
        mouse_y = event->mouse.y;

        float position_x = SCREEN_WIDTH / 2.0f;
        float text_try_again = SCREEN_HEIGHT / 2.0f + 10.0f;
        float text_selection = SCREEN_HEIGHT / 2.0f + 40.0f;
        float text_menu = SCREEN_HEIGHT / 2.0f + 70.0f;

        float width_try_again = al_get_text_width(font, "Tentar Novamente");
        float height_try_again = al_get_font_line_height(font);

        float width_selection = al_get_text_width(font, "Seleção");
        float height_selection = al_get_font_line_height(font);

        float width_menu = al_get_text_width(font, "Menu");
        float height_menu = al_get_font_line_height(font);

        bool clicked = (event->type == ALLEGRO_EVENT_MOUSE_BUTTON_DOWN && event->mouse.button == 1);

        if (mouse_x >= position_x - width_try_again / 2.0f && mouse_x <= position_x + width_try_again / 2.0f &&
            mouse_y >= text_try_again && mouse_y <= text_try_again + height_try_again) {
            *selected_option = 1;
            if (clicked) {
                ctx->current_state = STATE_PLAYING;
            }
        }
        else if (mouse_x >= position_x - width_selection / 2.0f && mouse_x <= position_x + width_selection / 2.0f &&
            mouse_y >= text_selection && mouse_y <= text_selection + height_selection) {
            *selected_option = 2;
            if (clicked) {
                ctx->current_state = STATE_SELECTION;
            }
        }
        else if (mouse_x >= position_x - width_menu / 2.0f && mouse_x <= position_x + width_menu / 2.0f &&
            mouse_y >= text_menu && mouse_y <= text_menu + height_menu) {
            *selected_option = 3;
            if (clicked) {
                ctx->current_state = STATE_MENU;
            }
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

void menu_render( ALLEGRO_FONT* font_regular, ALLEGRO_FONT* font_bold, int select_option) {

    ALLEGRO_COLOR c_white = al_map_rgb(255, 255, 255);
    ALLEGRO_COLOR selected = al_map_rgb(235, 195, 55);

    ALLEGRO_COLOR color_start = (select_option == 1) ? selected : c_white;
    ALLEGRO_COLOR color_tutorial = (select_option == 2) ? selected : c_white;
    ALLEGRO_COLOR color_exit = (select_option == 3) ? selected : c_white;

    ALLEGRO_FONT* font_start = (select_option == 1) ? font_bold : font_regular;
    ALLEGRO_FONT* font_tutorial = (select_option == 2) ? font_bold : font_regular;
    ALLEGRO_FONT* font_exit = (select_option == 3) ? font_bold : font_regular;

    const char* text_init = (select_option == 1) ? "> INICIAR JOGO <" : "INICIAR JOGO";
    const char* text_selection = (select_option == 2) ? "> INSTRUCOES DE JOGO <" : "INSTRUCOES DE JOGO";
    const char* text_exit = (select_option == 3) ? "> SAIR DO JOGO <" : "SAIR DO JOGO";

    al_clear_to_color(al_map_rgb(20, 20, 30));
    al_draw_text(font_bold, al_map_rgb(255, 255, 255), SCREEN_WIDTH / 2, SCREEN_HEIGHT * 0.20, ALLEGRO_ALIGN_CENTER, "=== A LENDA DE ROBIN RÃ ===");
    al_draw_text(font_start, color_start, SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2 + 10, ALLEGRO_ALIGN_CENTER, text_init);
    al_draw_text(font_tutorial, color_tutorial, SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2 + 40, ALLEGRO_ALIGN_CENTER, text_selection);
    al_draw_text(font_exit, color_exit, SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2 + 70, ALLEGRO_ALIGN_CENTER, text_exit);
    al_draw_text(font_bold, c_white, SCREEN_WIDTH / 2, SCREEN_HEIGHT / 1.2 , ALLEGRO_ALIGN_CENTER, "© DELTA_OPS 2026");
}

void tutorial_render(ALLEGRO_BITMAP* background) {
    if (background == NULL)
        return;

    al_draw_scaled_bitmap(background,0.0f, 0.0f, al_get_bitmap_width(background), al_get_bitmap_height(background), 0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, 0);
}

static void get_level_box_rect(int index, int* out_x, int* out_y, int* out_w, int* out_h) {
    int rect_width = 240;
    int rect_height = 170;
    int gap_x = 48;
    int start_x = (SCREEN_WIDTH - (4 * rect_width + 3 * gap_x)) / 2;
    int y_rows[2] = { 150, 410 };

    int col = index % 4;
    int row = index / 4;

    *out_x = start_x + col * (rect_width + gap_x);
    *out_y = y_rows[row];
    *out_w = rect_width;
    *out_h = rect_height;
}

void select_level_render(ALLEGRO_FONT* font, GameContext game_context, float mouse_x, float mouse_y) {
    ALLEGRO_COLOR color_free = al_map_rgb(255, 255, 255);
    ALLEGRO_COLOR color_blocked = al_map_rgb(90, 90, 100);
    ALLEGRO_COLOR color_selected = al_map_rgb(235, 195, 55);

    const char* labels[8] = {
        "LINEAR", "QUADRATICA", "EXPONENCIAL", "LOGARITMICA",
        "SENOIDAL", "BOSS ATO I", "BOSS ATO II", "BOSS FINAL"
    };

    const char* label = "PONTUAÇÃO : ";
    int text_x = 20;
    int text_y = 20;
    int label_width = al_get_text_width(font, label);

    al_clear_to_color(al_map_rgb(20, 38, 26));

    al_draw_text(font, color_selected, SCREEN_WIDTH / 2, 20, ALLEGRO_ALIGN_CENTER, "TELA DE SELEÇÃO");
    al_draw_text(font, color_selected, 20, 20, ALLEGRO_ALIGN_LEFT, label);
    al_draw_textf(font, color_free, text_x + label_width, text_y, ALLEGRO_ALIGN_LEFT, "%d", game_context.score);

    for (int i = 0; i < 8; i++) {
        int x, y, w, h;
        get_level_box_rect(i, &x, &y, &w, &h);

        bool unlocked = (game_context.score >= i);
        bool hovered = (mouse_x > x && mouse_x < x + w && mouse_y > y && mouse_y < y + h);
        ALLEGRO_COLOR color = unlocked ? (hovered ? color_selected : color_free) : color_blocked;

        al_draw_text(font, color, x + w / 2, y - 30, ALLEGRO_ALIGN_CENTER, labels[i]);
        al_draw_rectangle(x, y, x + w, y + h, color, 2);
    }
}

void game_over_render(ALLEGRO_FONT* font_regular, ALLEGRO_FONT* font_bold, int select_option) {

    ALLEGRO_COLOR color_white = al_map_rgb(255, 255, 255);
    ALLEGRO_COLOR selected = al_map_rgb(235, 195, 55);
    ALLEGRO_COLOR color_red = al_map_rgb(210, 75, 65);

    ALLEGRO_COLOR color_try_again = (select_option == 1) ? selected : color_white;
    ALLEGRO_COLOR color_selection = (select_option == 2) ? selected : color_white;
    ALLEGRO_COLOR color_menu = (select_option == 3) ? selected : color_white;

    ALLEGRO_FONT* font_try_again = (select_option == 1) ? font_bold : font_regular;
    ALLEGRO_FONT* font_selection = (select_option == 2) ? font_bold : font_regular;
    ALLEGRO_FONT* font_menu = (select_option == 3) ? font_bold : font_regular;

    const char* label_try_again = (select_option == 1) ? "> Tentar Novamente <" : "Tentar Novamente";
    const char* label_selection = (select_option == 2) ? "> Seleção <" : "Seleção";
    const char* label_menu = (select_option == 3) ? "> Menu <" : "Menu";

    float position_x = SCREEN_WIDTH / 2.0f;
    float line_height = SCREEN_HEIGHT * 0.20f + al_get_font_line_height(font_bold) + 10.0f;

    al_clear_to_color(al_map_rgb(18, 24, 21));

    al_draw_text(font_regular, color_white, position_x, line_height + 20.0f, ALLEGRO_ALIGN_CENTER, "As flechas acabaram...");

    al_draw_text(font_bold, color_red, position_x, SCREEN_HEIGHT * 0.20f, ALLEGRO_ALIGN_CENTER, "GAME OVER");
    al_draw_text(font_try_again, color_try_again, position_x, SCREEN_HEIGHT / 2 + 10, ALLEGRO_ALIGN_CENTER, label_try_again);
    al_draw_text(font_selection, color_selection, position_x, SCREEN_HEIGHT / 2 + 40, ALLEGRO_ALIGN_CENTER, label_selection);
    al_draw_text(font_menu, color_menu, position_x, SCREEN_HEIGHT / 2 + 70, ALLEGRO_ALIGN_CENTER, label_menu);
}

void level_complete_render(ALLEGRO_FONT* font_regular, ALLEGRO_FONT* font_bold, int select_option) {

    ALLEGRO_COLOR c_white = al_map_rgb(255, 255, 255);
    ALLEGRO_COLOR selected = al_map_rgb(235, 195, 55);
    ALLEGRO_COLOR green_bg = al_map_rgb(20, 38, 26);

    ALLEGRO_COLOR color_next_level = (select_option == 1) ? selected : c_white;
    ALLEGRO_COLOR color_selection = (select_option == 2) ? selected : c_white;
    ALLEGRO_COLOR color_menu = (select_option == 3) ? selected : c_white;

    ALLEGRO_FONT* font_next_level = (select_option == 1) ? font_bold : font_regular;
    ALLEGRO_FONT* font_selection = (select_option == 2) ? font_bold : font_regular;
    ALLEGRO_FONT* font_menu = (select_option == 3) ? font_bold : font_regular;

    const char* text_next_level = (select_option == 1) ? "> Proximo Nivel <" : "Proximo Nivel";
    const char* text_selection = (select_option == 2) ? "> Seleção <" : "Seleção";
    const char* text_menu = (select_option == 3) ? "> Menu <" : "Menu";

    al_clear_to_color(green_bg);
    al_draw_text(font_bold, selected, SCREEN_WIDTH / 2, SCREEN_HEIGHT * 0.20, ALLEGRO_ALIGN_CENTER, "LEVEL COMPLETO !");
    al_draw_text(font_next_level, color_next_level, SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2 + 10, ALLEGRO_ALIGN_CENTER, text_next_level);
    al_draw_text(font_selection, color_selection, SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2 + 40, ALLEGRO_ALIGN_CENTER, text_selection);
    al_draw_text(font_menu, color_menu, SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2 + 70, ALLEGRO_ALIGN_CENTER, text_menu);
}

void game_win_render(ALLEGRO_FONT* font_regular, ALLEGRO_FONT* font_bold, int select_option, int score) {

    //pensando em colocar um background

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

LevelContext verificate_click(float mouse_x, float mouse_y, int player_score) {
    for (int i = 0; i < 8; i++) {
        int x, y, w, h;
        get_level_box_rect(i, &x, &y, &w, &h);

        if (mouse_x > x && mouse_x < (x + w) && mouse_y > y && mouse_y < (y + h)) {
            return (player_score >= i) ? (LevelContext)i : NONE;
        }
    }
    return NONE;
}