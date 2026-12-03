#ifndef LEVEL_MANAGER_H
#define LEVEL_MANAGER_H

#include <stdbool.h>
#include <allegro5/allegro5.h>
#include <allegro5/allegro_font.h>
#include "math_engine.h"

typedef struct {
    const char* title;
    const char* history;
    const char* explanation_a;
    const char* explanation_b;
    const char* explanation_c;
    bool status;
} LevelExplanation;

typedef struct {
    float x;
    float y;
    float width;
    float height;
    int current_sprite;
    int total_sprites;
    ALLEGRO_BITMAP* collision_sprite;
} CollisionTargetArea;

typedef struct {
    float x_min;
    float y_min;
    float x_max;
    float y_max;
} CollisionArea;

typedef struct {
    const char* title;
    const char* objective;
    FunctionType function_type;
    float initial_a;
    float initial_b;
    float initial_c;
    CollisionTargetArea target;
    const CollisionArea* obstacles;
    int obstacle_count;

    int score_necessary;

    float start_y;
    ALLEGRO_BITMAP* backgroud;
} LevelDefinition;

typedef enum {
    SHOT_IN_FLIGHT,
    SHOT_HIT_TARGET,
    SHOT_HIT_OBSTACLE,
    SHOT_MISSED
} ShotResult;

extern LevelDefinition levels[];
extern const int levels_count;
ShotResult check_shot_result(const LevelDefinition* level, float x, float y);
extern LevelExplanation levels_context[];
void draw_explanation(ALLEGRO_FONT* font, LevelExplanation* levels_context);

#endif