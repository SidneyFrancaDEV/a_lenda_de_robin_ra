#ifndef SPRITES_MANEGER_H 
#define SPRITES_MANEGER_H

#define COLUMNS_ROBIN_RA_SPRITE 8
#define LINES_ROBIN_RA_SPRITE 2

#include <allegro5/allegro5.h>
#include "level_manager.h"

typedef enum {
    DEFAULT = 0,
    ATTACK =  1,
    VICTORY = 2,
    DEFAET =  3,
}CharacterState;

typedef struct {
	ALLEGRO_BITMAP* robin_ra;
    float position_X;
    float position_Y;
	float width;
    float height;
    bool already_attack;
    int current_sprite;
    CharacterState state;
}PlayerSprite;

//APESAR DA FLECHA NAO TER SPRITE, EU COLOQUEI AQUI PQ A GENTE VAI ADICIONAR DEPOIS

typedef struct Arrow {
    float pos_x;
    float pos_y;
    float vel;
    float width;
    float height;
    bool is_flying;
} Arrow;

void draw_player(PlayerSprite player);
void draw_target(CollisionTargetArea target);
void draw_princess(ALLEGRO_BITMAP* sprite, float x, float y, float w, float h, int current_frame, int total_frames);
void destroy_player(PlayerSprite* player);
void destroy_target(CollisionTargetArea* target);

#endif