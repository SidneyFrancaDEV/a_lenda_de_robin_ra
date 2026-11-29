#ifndef GAME_CONFIG_H
#define GAME_CONFIG_H

#include "hud.h"

#define SCREEN_WIDTH  1280 
#define SCREEN_HEIGHT 720 
#define FPS           60

#define PIXELS_PER_UNIT 52.0f
#define WORLD_MAX_X     16
#define WORLD_MAX_Y (WORLD_MAX_X - 7) 

#define GRAPH_GAP 5.0f
#define WORLD_BASE_X  224.0f
#define WORLD_BASE_Y  (SCREEN_HEIGHT - BOTTOM_PANEL_HEIGHT - GRAPH_GAP)

// Conversão de unidades matemática para pixels da tela
float scale_to_screen_x(float math_x);
float scale_to_screen_y(float math_y);

#endif 