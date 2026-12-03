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

void level_complete_process_events(ALLEGRO_EVENT* event, GameContext* ctx, ALLEGRO_FONT* font_regular, ALLEGRO_FONT* font_bold, int* current_level, int* selected_option, float mouse_x, float mouse_y) {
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
            else if (*selected_option == 2) {
                ctx->current_state = STATE_SELECTION;
                (*current_level)++;
                ctx->score++;
            }
            else if (*selected_option == 3) {
                ctx->current_state = STATE_MENU;
                (*current_level)++;
                ctx->score++;
            }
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

        float text_height_regular = al_get_font_line_height(font_regular);
        float text_height_bold = al_get_font_line_height(font_bold);

        float width_next_level_regular = al_get_text_width(font_regular, "Continuar");
        float width_next_level_bold = al_get_text_width(font_bold, "> Continuar <");

        float width_selection_regular = al_get_text_width(font_regular, "Escolher fase");
        float width_selection_bold = al_get_text_width(font_bold, "> Escolher fase <");

        float width_menu_regular = al_get_text_width(font_regular, "Menu");
        float width_menu_bold = al_get_text_width(font_bold, "> Menu <");

        bool next_level_mouse_position = (mouse_x >= position_x - width_next_level_regular / 2.0f && mouse_x <= position_x + width_next_level_regular / 2.0f &&
            mouse_y >= text_next_level && mouse_y <= text_next_level + text_height_regular);
        bool next_level_mouse_clicked = (mouse_x >= position_x - width_next_level_bold / 2.0f && mouse_x <= position_x + width_next_level_bold / 2.0f &&
            mouse_y >= text_next_level && mouse_y <= text_next_level + text_height_bold);

        bool selection_mouse_position = (mouse_x >= position_x - width_selection_regular / 2.0f && mouse_x <= position_x + width_selection_regular / 2.0f &&
            mouse_y >= text_selection && mouse_y <= text_selection + text_height_regular);
        bool selection_mouse_clicked = (mouse_x >= position_x - width_selection_bold / 2.0f && mouse_x <= position_x + width_selection_bold / 2.0f &&
            mouse_y >= text_selection && mouse_y <= text_selection + text_height_bold);

        bool menu_mouse_position = (mouse_x >= position_x - width_menu_regular / 2.0f && mouse_x <= position_x + width_menu_regular / 2.0f &&
            mouse_y >= text_menu && mouse_y <= text_menu + text_height_regular);
        bool menu_mouse_clicked = (mouse_x >= position_x - width_menu_bold / 2.0f && mouse_x <= position_x + width_menu_bold / 2.0f &&
            mouse_y >= text_menu && mouse_y <= text_menu + text_height_bold);

        bool clicked = (event->type == ALLEGRO_EVENT_MOUSE_BUTTON_DOWN && event->mouse.button == 1);

        if (next_level_mouse_position) {
            *selected_option = 1;
            if (clicked && next_level_mouse_clicked) {
               (*current_level)++;
                ctx->score++;

                if (*current_level < levels_count)
                    ctx->current_state = STATE_PLAYING;
                else
                    ctx->current_state = STATE_GAME_WIN;
            }
        }
        else if (selection_mouse_position) {
            *selected_option = 2;
            if (clicked && selection_mouse_clicked) {
                (*current_level)++;
                ctx->score++;
                ctx->current_state = STATE_SELECTION;
            }
        }
        else if (menu_mouse_position) {
            *selected_option = 3;
            if (clicked && menu_mouse_clicked) {
                (*current_level)++;
                ctx->score++;
                ctx->current_state = STATE_MENU;
            }
        }
    }
}

void menu_process_events(ALLEGRO_EVENT* event, GameContext* ctx, ALLEGRO_FONT* font_regular, ALLEGRO_FONT* font_bold,  int* selected_option, float mouse_x, float mouse_y) {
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

        float text_height_regular = al_get_font_line_height(font_regular);
        float text_height_bold = al_get_font_line_height(font_bold);

        float width_init_regular = al_get_text_width(font_regular, "Jogar");
        float width_init_bold = al_get_text_width(font_bold, "> Jogar <");

        float width_tutorial_regular = al_get_text_width(font_regular, "Como jogar");
        float width_tutorial_bold = al_get_text_width(font_bold, "> Como jogar <");

        float width_exit_regular = al_get_text_width(font_regular, "Sair");
        float width_exit_bold = al_get_text_width(font_bold, "> Sair <");

        bool clicked = (event->type == ALLEGRO_EVENT_MOUSE_BUTTON_DOWN && event->mouse.button == 1);

        bool mouse_position_select = (mouse_x >= position_x - width_init_regular / 2.0f && mouse_x <= position_x + width_init_regular / 2.0f &&
            mouse_y >= text_int_y && mouse_y <= text_int_y + text_height_regular);
        bool mouse_clicked_select = (mouse_x >= position_x - width_init_bold / 2.0f && mouse_x <= position_x + width_init_bold / 2.0f &&
            mouse_y >= text_int_y && mouse_y <= text_int_y + text_height_bold);

        bool mouse_position_tutorial = (mouse_x >= position_x - width_tutorial_regular / 2.0f && mouse_x <= position_x + width_tutorial_regular / 2.0f &&
            mouse_y >= text_tutorial_y && mouse_y <= text_tutorial_y + text_height_regular);
        bool mouse_clicked_tutorial = (mouse_x >= position_x - width_tutorial_bold / 2.0f && mouse_x <= position_x + width_tutorial_bold / 2.0f &&
            mouse_y >= text_tutorial_y && mouse_y <= text_tutorial_y + text_height_bold);

        bool mouse_position_exit = (mouse_x >= position_x - width_exit_regular / 2.0f && mouse_x <= position_x + width_exit_regular / 2.0f &&
            mouse_y >= text_exit_y && mouse_y <= text_exit_y + text_height_regular);
        bool mouse_clicked_exit = (mouse_x >= position_x - width_exit_bold / 2.0f && mouse_x <= position_x + width_exit_bold / 2.0f &&
            mouse_y >= text_exit_y && mouse_y <= text_exit_y + text_height_bold);

        if (mouse_position_select) {
            *selected_option = 1;
            if (clicked && mouse_clicked_select) {
                ctx->current_state = STATE_SELECTION;
            }
        }
        else if (mouse_position_tutorial) {
            *selected_option = 2;
            if (clicked && mouse_clicked_tutorial) {
                ctx->current_state = STATE_TUTORIAL;
            }
        }
        else if (mouse_position_exit) {
            *selected_option = 3;
            if (clicked && mouse_clicked_exit) {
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

void game_over_process_events(ALLEGRO_EVENT* event, GameContext* ctx, LevelState* lvl, ALLEGRO_FONT* font_regular, ALLEGRO_FONT* font_bold, int* selected_option, float mouse_x, float mouse_y) {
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

        float regular_text_height = al_get_font_line_height(font_regular);
        float bold_text_height = al_get_font_line_height(font_bold);

        float width_try_again_regular = al_get_text_width(font_regular, "Tentar de novo");
        float width_try_again_bold = al_get_text_width(font_bold, "> Tentar de novo <");

        float width_selection_regular = al_get_text_width(font_regular, "Escolher fase");
        float width_selection_bold = al_get_text_width(font_bold, "> Escolher fase <");

        float width_menu_regular = al_get_text_width(font_regular, "Menu");
        float width_menu_bold = al_get_text_width(font_bold, "> Menu <");

        bool try_again_mouse_position = (mouse_x >= position_x - width_try_again_regular / 2.0f && mouse_x <= position_x + width_try_again_regular / 2.0f &&
            mouse_y >= text_try_again && mouse_y <= text_try_again + regular_text_height);
        bool try_again_mouse_clicked = (mouse_x >= position_x - width_try_again_bold / 2.0f && mouse_x <= position_x + width_try_again_bold / 2.0f &&
            mouse_y >= text_try_again && mouse_y <= text_try_again + bold_text_height);

        bool selection_mouse_position = (mouse_x >= position_x - width_selection_regular / 2.0f && mouse_x <= position_x + width_selection_regular / 2.0f &&
            mouse_y >= text_selection && mouse_y <= text_selection + regular_text_height);
        bool selection_mouse_clicked = (mouse_x >= position_x - width_selection_bold / 2.0f && mouse_x <= position_x + width_selection_bold / 2.0f &&
            mouse_y >= text_selection && mouse_y <= text_selection + bold_text_height);

        bool menu_mouse_position = (mouse_x >= position_x - width_menu_regular / 2.0f && mouse_x <= position_x + width_menu_regular / 2.0f &&
            mouse_y >= text_menu && mouse_y <= text_menu + regular_text_height);
        bool menu_mouse_clicked = (mouse_x >= position_x - width_menu_bold / 2.0f && mouse_x <= position_x + width_menu_bold / 2.0f &&
            mouse_y >= text_menu && mouse_y <= text_menu + bold_text_height);

        bool clicked = (event->type == ALLEGRO_EVENT_MOUSE_BUTTON_DOWN && event->mouse.button == 1);

        if (try_again_mouse_position) {
            *selected_option = 1;
            if (clicked && try_again_mouse_clicked) {
                ctx->current_state = STATE_PLAYING;
            }
        }
        else if (selection_mouse_position) {
            *selected_option = 2;
            if (clicked && selection_mouse_clicked) {
                ctx->current_state = STATE_SELECTION;
            }
        }
        else if (menu_mouse_position) {
            *selected_option = 3;
            if (clicked && menu_mouse_clicked) {
                ctx->current_state = STATE_MENU;
            }
        }
    }
}

void game_win_process_events(ALLEGRO_EVENT* event, GameContext* ctx, LevelState* lvl, ALLEGRO_FONT* font_regular, ALLEGRO_FONT* font_bold, int* selected_option, float mouse_x, float mouse_y) {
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
    if (event->type == ALLEGRO_EVENT_MOUSE_AXES || event->type == ALLEGRO_EVENT_MOUSE_BUTTON_DOWN) {
        mouse_x = event->mouse.x;
        mouse_y = event->mouse.y;

        float position_x = SCREEN_WIDTH / 2.0f;
        float text_selection = SCREEN_HEIGHT / 2.0f + 10.0f;
        float text_menu = SCREEN_HEIGHT / 2.0f + 40.0f;

        float regular_text_height = al_get_font_line_height(font_regular);
        float bold_text_height = al_get_font_line_height(font_bold);

        float width_selection_regular = al_get_text_width(font_regular, "Escolher fase");
        float width_selection_bold = al_get_text_width(font_bold, "> Escolher fase <");

        float width_menu_regular = al_get_text_width(font_regular, "Menu");
        float width_menu_bold = al_get_text_width(font_bold, "> Menu <");

        bool selection_mouse_position = (mouse_x >= position_x - width_selection_regular / 2.0f && mouse_x <= position_x + width_selection_regular / 2.0f &&
            mouse_y >= text_selection && mouse_y <= text_selection + regular_text_height);
        bool selection_mouse_clicked = (mouse_x >= position_x - width_selection_bold / 2.0f && mouse_x <= position_x + width_selection_bold / 2.0f &&
            mouse_y >= text_selection && mouse_y <= text_selection + bold_text_height);

        bool menu_mouse_position = (mouse_x >= position_x - width_menu_regular / 2.0f && mouse_x <= position_x + width_menu_regular / 2.0f &&
            mouse_y >= text_menu && mouse_y <= text_menu + regular_text_height);
        bool menu_mouse_clicked = (mouse_x >= position_x - width_menu_bold / 2.0f && mouse_x <= position_x + width_menu_bold / 2.0f &&
            mouse_y >= text_menu && mouse_y <= text_menu + bold_text_height);

        bool clicked = (event->type == ALLEGRO_EVENT_MOUSE_BUTTON_DOWN && event->mouse.button == 1);

        if (selection_mouse_position) {
            *selected_option = 1;
            if (clicked && selection_mouse_clicked) {
                ctx->current_state = STATE_SELECTION;
            }
        }
        else if (menu_mouse_position) {
            *selected_option = 2;
            if (clicked && menu_mouse_clicked) {
                ctx->current_state = STATE_MENU;
            }
        }
    }
}

void menu_render(ALLEGRO_BITMAP* background, ALLEGRO_FONT* font_regular, ALLEGRO_FONT* font_bold, int select_option) {
    ALLEGRO_COLOR c_white = al_map_rgb(194, 214, 146);
    ALLEGRO_COLOR selected = al_map_rgb(235, 195, 55);
    ALLEGRO_COLOR color_start = (select_option == 1) ? selected : c_white;
    ALLEGRO_COLOR color_tutorial = (select_option == 2) ? selected : c_white;
    ALLEGRO_COLOR color_exit = (select_option == 3) ? selected : c_white;

    const char* text_init = (select_option == 1) ? "> Jogar <" : "Jogar";
    const char* text_selection = (select_option == 2) ? "> Como jogar <" : "Como jogar";
    const char* text_exit = (select_option == 3) ? "> Sair <" : "Sair";

    al_clear_to_color(al_map_rgb(20, 20, 30));

    if (background != NULL) {
        float bg_w = (float)al_get_bitmap_width(background);
        float bg_h = (float)al_get_bitmap_height(background);
        al_draw_scaled_bitmap(background, 0, 0, bg_w, bg_h,0, 0, (float)SCREEN_WIDTH, (float)SCREEN_HEIGHT, 0);
    }

    al_draw_text(font_regular, color_start, SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2 + 10, ALLEGRO_ALIGN_CENTER, text_init);
    al_draw_text(font_regular, color_tutorial, SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2 + 40, ALLEGRO_ALIGN_CENTER, text_selection);
    al_draw_text(font_regular, color_exit, SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2 + 70, ALLEGRO_ALIGN_CENTER, text_exit);
    al_draw_text(font_bold, c_white, SCREEN_WIDTH / 2, SCREEN_HEIGHT / 1.2, ALLEGRO_ALIGN_CENTER, "© DELTA_OPS 2026");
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
        "Linear", "Quadrática", "Exponencial", "Logarítmica",
        "Senoidal", "Chefe - Ato I", "Chefe - Ato II", "Chefe final"
    };

    const char* label = "Pontuação: ";
    int text_x = 20;
    int text_y = 20;
    int label_width = al_get_text_width(font, label);

    al_clear_to_color(al_map_rgb(20, 38, 26));

    al_draw_text(font, color_selected, SCREEN_WIDTH / 2, 20, ALLEGRO_ALIGN_CENTER, "Escolha uma fase");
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

    const char* label_try_again = (select_option == 1) ? "> Tentar de novo <" : "Tentar de novo";
    const char* label_selection = (select_option == 2) ? "> Escolher fase <" : "Escolher fase";
    const char* label_menu = (select_option == 3) ? "> Menu <" : "Menu";

    float position_x = SCREEN_WIDTH / 2.0f;
    float line_height = SCREEN_HEIGHT * 0.20f + al_get_font_line_height(font_bold) + 10.0f;

    al_clear_to_color(al_map_rgb(18, 24, 21));

    al_draw_text(font_bold, color_red, position_x, SCREEN_HEIGHT * 0.20f, ALLEGRO_ALIGN_CENTER, "Sem disparos");
    al_draw_text(font_regular, color_try_again, position_x, SCREEN_HEIGHT / 2 + 10, ALLEGRO_ALIGN_CENTER, label_try_again);
    al_draw_text(font_regular, color_selection, position_x, SCREEN_HEIGHT / 2 + 40, ALLEGRO_ALIGN_CENTER, label_selection);
    al_draw_text(font_regular, color_menu, position_x, SCREEN_HEIGHT / 2 + 70, ALLEGRO_ALIGN_CENTER, label_menu);
}

void level_complete_render(ALLEGRO_FONT* font_regular, ALLEGRO_FONT* font_bold, int select_option) {

    ALLEGRO_COLOR c_white = al_map_rgb(255, 255, 255);
    ALLEGRO_COLOR selected = al_map_rgb(235, 195, 55);
    ALLEGRO_COLOR green_bg = al_map_rgb(20, 38, 26);

    ALLEGRO_COLOR color_next_level = (select_option == 1) ? selected : c_white;
    ALLEGRO_COLOR color_selection = (select_option == 2) ? selected : c_white;
    ALLEGRO_COLOR color_menu = (select_option == 3) ? selected : c_white;

    const char* text_next_level = (select_option == 1) ? "> Continuar <" : "Continuar";
    const char* text_selection = (select_option == 2) ? "> Escolher fase <" : "Escolher fase";
    const char* text_menu = (select_option == 3) ? "> Menu <" : "Menu";

    al_clear_to_color(green_bg);

    float title_x1 = SCREEN_WIDTH * 0.30f;
    float title_x2 = SCREEN_WIDTH * 0.70f;

    float title_y1 = SCREEN_HEIGHT * 0.14f;
    float title_y2 = SCREEN_HEIGHT * 0.27f;

    al_draw_line(title_x1 + 12, title_y2 - 28, title_x2 - 12, title_y2 - 28,selected, 1.0f);
    al_draw_text(font_bold,selected,SCREEN_WIDTH / 2.0f,(title_y1 + title_y2) / 2.0f - al_get_font_line_height(font_bold) / 2.0f,ALLEGRO_ALIGN_CENTER,"Fase concluída" );
    al_draw_text(font_regular, c_white, SCREEN_WIDTH / 2.0f, title_y2 - 10 - al_get_font_line_height(font_bold) / 2.0f, ALLEGRO_ALIGN_CENTER, "Alvo acertado!");

    al_draw_text(font_regular, color_next_level, SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2 + 10, ALLEGRO_ALIGN_CENTER, text_next_level);
    al_draw_text(font_regular, color_selection, SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2 + 40, ALLEGRO_ALIGN_CENTER, text_selection);
    al_draw_text(font_regular, color_menu, SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2 + 70, ALLEGRO_ALIGN_CENTER, text_menu);
}

void game_win_render(ALLEGRO_BITMAP* background, ALLEGRO_FONT* font_regular, ALLEGRO_FONT* font_bold, int select_option, int score) {
    ALLEGRO_COLOR c_white = al_map_rgb(194, 214, 146);
    ALLEGRO_COLOR selected = al_map_rgb(235, 195, 55);
    ALLEGRO_COLOR color_selection = (select_option == 1) ? selected : c_white;
    ALLEGRO_COLOR color_menu = (select_option == 2) ? selected : c_white;

    al_clear_to_color(al_map_rgb(20, 20, 30));

    if (background != NULL) {
        float bg_w = (float)al_get_bitmap_width(background);
        float bg_h = (float)al_get_bitmap_height(background);
        al_draw_scaled_bitmap(background, 0, 0, bg_w, bg_h, 0, 0, (float)SCREEN_WIDTH, (float)SCREEN_HEIGHT, 0);
    }

    const char* text_selection = (select_option == 1) ? "> Escolher fase <" : "Escolher fase";
    const char* text_menu = (select_option == 2) ? "> Menu <" : "Menu";

    al_draw_text(font_bold, selected, SCREEN_WIDTH / 2, SCREEN_HEIGHT * 0.20, ALLEGRO_ALIGN_CENTER, "Princesa resgatada!");
    al_draw_textf(font_regular, c_white, SCREEN_WIDTH / 2, SCREEN_HEIGHT * 0.25, ALLEGRO_ALIGN_CENTER, "Sua pontuação : %d", score);
    al_draw_text(font_regular, color_selection, SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2 + 10, ALLEGRO_ALIGN_CENTER, text_selection);
    al_draw_text(font_regular, color_menu, SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2 + 40, ALLEGRO_ALIGN_CENTER, text_menu);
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