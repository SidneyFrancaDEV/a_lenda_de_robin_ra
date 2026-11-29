#include "../include/level_manager.h"
#include "../include/game_config.h"

#define ARRAY_COUNT(array) ((int)(sizeof(array) / sizeof((array)[0])))

static const CollisionArea level_1_obstacles[] = {
    { 2.4f, 0.0f, 3.6f, 0.6f }
};

static const CollisionArea level_2_obstacles[] = {
    { 0.8f, 0.0f, 1.1f, 4.5f }
};

static const CollisionArea level_3_obstacles[] = {
    { 0.8f, 0.0f, 1.1f, 4.5f }
};

static const CollisionArea level_4_obstacles[] = {
    { 0.8f, 0.0f, 1.1f, 4.5f }
};

static const CollisionArea level_5_obstacles[] = {
    { 0.8f, 0.0f, 1.1f, 4.5f }
};

static const CollisionArea level_6_obstacles[] = {
  
    { 0.0f, 0.0f, 0.0f, 0.0f }
};

// A ordem desse cara define a ordem dos niveis.
LevelDefinition levels[] = {
    {
        "O DISPARO CERTEIRO", "pensar depois",
        FUNC_LINEAR, -0.1f, 0.4f, 0.5f,
        {0.0f, 0.0f, 0.0f, 0.0f, NULL},
        level_1_obstacles, ARRAY_COUNT(level_1_obstacles), 0
    },
    {
        "O IMPACTO DA PARÁBOLA", "pensar depois",
        FUNC_QUADRATIC, -1.5f, 6.0f, 0.5f,
        {0.0f, 0.0f, 0.0f, 0.0f, NULL},
        level_2_obstacles, ARRAY_COUNT(level_2_obstacles), 1
    },
    {
        "A ASCENSÃO IMPLACÁVEL", "pensar depois",
        FUNC_EXPONENTIAL, -1.5f, 6.0f, 0.5f,
        {0.0f, 0.0f, 0.0f, 0.0f, NULL},
        level_2_obstacles, ARRAY_COUNT(level_3_obstacles), 2
    },
    {
        "O FREIO DA GRAVIDADE", "pensar depois",
        FUNC_LOGARITHMIC, -1.5f, 6.0f, 0.5f,
        {0.0f, 0.0f, 0.0f, 0.0f, NULL},
        level_2_obstacles, ARRAY_COUNT(level_4_obstacles), 3
    },
    {
        "A DANÇA DAS ONDAS", "pensar depois",
        FUNC_SINUSOIDAL, -1.5f, 6.0f, 0.5f,
        {0.0f, 0.0f, 0.0f, 0.0f, NULL},
        level_2_obstacles, ARRAY_COUNT(level_5_obstacles), 4
    },
    {
        "A EQUAÇÃO DO CAOS", "pensar depois",
        FUNC_NONE, 0.0f, 0.0f, 0.0f,
        {0.0f, 0.0f, 0.0f, 0.0f, NULL},
        level_6_obstacles, ARRAY_COUNT(level_6_obstacles), 5
    }
};

const int level_count = ARRAY_COUNT(levels);

static bool arrow_is_inside_area(float x, float y, CollisionArea area) {
    return x >= area.x_min && x <= area.x_max &&
        y >= area.y_min && y <= area.y_max;
}

static bool arrow_is_inside_target(float x, float y, CollisionTargetArea target) {
    //float screen_w = SCREEN_WIDTH - WORLD_BASE_X - GRAPH_GAP;
    //float screen_h = WORLD_BASE_Y - TOP_PANEL_HEIGHT - GRAPH_GAP;

    float world_w = target.width / PIXELS_PER_UNIT;
    float world_h = target.height / PIXELS_PER_UNIT;

    // Se o sprite for desenhado com topo em scale_to_screen_y(target.y):
    return x >= target.x && x <= (target.x + world_w) &&
        y >= (target.y - world_h) && y <= target.y;
}

ShotResult level_check_shot(const LevelDefinition* level, float x, float y) {
    
    CollisionArea field = { 0.0f, 0.0f, WORLD_MAX_X, WORLD_MAX_Y };

    if (!arrow_is_inside_area(x, y, field))
        return SHOT_MISSED;

    for (int i = 0; i < level->obstacle_count; i++) {
        if (arrow_is_inside_area(x, y, level->obstacles[i]))
            return SHOT_HIT_OBSTACLE;
    }

    if (arrow_is_inside_target(x, y, level->target))
        return SHOT_HIT_TARGET;

    return SHOT_IN_FLIGHT;
}
