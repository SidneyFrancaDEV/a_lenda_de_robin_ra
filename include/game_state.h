#ifndef GAME_STATE_H
#define GAME_STATE_H

#define LIVES 3

#include <allegro5/allegro5.h>
#include <allegro5/allegro_font.h>
#include <stdbool.h>

typedef enum {
    STATE_MENU,
    STATE_TUTORIAL,
    STATE_SELECTION,
    STATE_PLAYING,
    STATE_LEVEL_COMPLETE,
    STATE_PAUSE,
    STATE_GAME_WIN,
    STATE_GAME_OVER,
    STATE_EXIT
} GameState;

typedef enum {
    NONE = -1,
    LINEAR = 0,
    QUADRATIC = 1,
    EXPONENTIAL = 2,
    LOGARITHMIC = 3,
    SINUSOIDAL = 4,
    BOSS_1 = 5,
    BOSS_2 = 6,
    BOSS_3 = 7
}LevelContext;

typedef struct {
    GameState current_state;
    int score;
    bool is_running;
} GameContext;

typedef struct {
    int current_lives;
    int current_score;
} LevelState;

void menu_process_events(ALLEGRO_EVENT* event, GameContext* ctx, ALLEGRO_FONT* font_regular, ALLEGRO_FONT* font_bold, int* selected_option, float mouse_x, float mouse_y);
void selection_process_events(ALLEGRO_EVENT* event, GameContext* ctx);
void game_over_process_events(ALLEGRO_EVENT* event, GameContext* ctx, LevelState* lvl, ALLEGRO_FONT* font_regular, ALLEGRO_FONT* font_bold, int* selected_option, float mouse_x, float mouse_y);
void game_win_process_events(ALLEGRO_EVENT* event, GameContext* ctx, LevelState* lvl, ALLEGRO_FONT* font_regular, ALLEGRO_FONT* font_bold, int* selected_option, float mouse_x, float mouse_y);
void tutorial_process_events(ALLEGRO_EVENT* event, GameContext* ctx);
void level_complete_process_events(ALLEGRO_EVENT* event, GameContext* ctx, ALLEGRO_FONT* font_regular, ALLEGRO_FONT* font_bold, int* current_level, int* selected_option, float mouse_x, float mouse_y);

void level_complete_render(ALLEGRO_FONT* font_regular, ALLEGRO_FONT* font_bold, int select_option);
void menu_render(ALLEGRO_BITMAP* background, ALLEGRO_FONT* font_regular, ALLEGRO_FONT* font_bold, int select_option);
void game_over_render(ALLEGRO_FONT* font_regular, ALLEGRO_FONT* font_bold, int select_option);
void game_win_render(ALLEGRO_BITMAP* background, ALLEGRO_FONT* font_regular, ALLEGRO_FONT* font_bold, int select_option, int score);
void tutorial_render(ALLEGRO_BITMAP* background);
void select_level_render(ALLEGRO_FONT* font, GameContext game_context, float mouse_x, float mouse_y);

void verification_game_state(GameContext* ctx, LevelState* lvl);
LevelContext verificate_click(float mouse_x, float mouse_y, int player_score);

#endif