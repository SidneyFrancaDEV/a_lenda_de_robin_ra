#include <stdio.h>
#include <stdbool.h>
#include <math.h>
#include <allegro5/allegro5.h>
#include <allegro5/allegro_primitives.h>
#include <allegro5/allegro_font.h>
#include <allegro5/allegro_ttf.h>
#include <allegro5/allegro_image.h>
#include <allegro5/mouse.h>

#include "../include/game_config.h"
#include "../include/math_engine.h"
#include "../include/sprites_maneger.h"
#include "../include/game_state.h"
#include "../include/param_selector.h"
#include "../include/hud.h"
#include "../include/level_manager.h"


int trail_counter = 0;
float trail_count_x[400] = { 0.0f };
float trail_count_y[400] = { 0.0f };

static void shoot(Arrow* arrow, const PlayerInput* input, ShotResult* shot_result) {
    //sempre zeramos o trail count;
    trail_counter = 0;

    if (input->function_type == FUNC_NONE)
        return;

    arrow->pos_x = 0.0f;
    arrow->pos_y = calculate_trajectory(input->function_type, 0.0f, input->a.value, input->b.value, input->c.value);
    arrow->is_flying = true;
    *shot_result = SHOT_IN_FLIGHT;
}

static void playing_process_events(ALLEGRO_EVENT* event, GameContext* ctx, const LevelDefinition* level, Arrow* arrow, ShotResult* shot_result, PlayerInput* player_input, ALLEGRO_FONT* font, bool* already_state) {
    if (!(*already_state)) {
        if (event->type == ALLEGRO_EVENT_KEY_DOWN && event->keyboard.keycode == ALLEGRO_KEY_ESCAPE) {
            ctx->current_state = STATE_SELECTION;
            return;
        }
        else if ((event->type == ALLEGRO_EVENT_KEY_DOWN && event->keyboard.keycode == ALLEGRO_KEY_ENTER) ||
                 (event->type == ALLEGRO_EVENT_MOUSE_BUTTON_DOWN && event->mouse.button == 1)) {
            *already_state = true;
        }
    }
    else {
        if (event->type == ALLEGRO_EVENT_KEY_DOWN && event->keyboard.keycode == ALLEGRO_KEY_ESCAPE) {
            ctx->current_state = STATE_SELECTION;
            *already_state = false;
            return;
        }

        if (arrow->is_flying)
            return;

        if (event->type == ALLEGRO_EVENT_KEY_DOWN) {
            switch (event->keyboard.keycode) {
            case ALLEGRO_KEY_1:
            case ALLEGRO_KEY_2:
            case ALLEGRO_KEY_3:
            case ALLEGRO_KEY_4:
            case ALLEGRO_KEY_5:
                if (level->function_type == FUNC_NONE)
                    player_input->function_type = (FunctionType)(FUNC_LINEAR + event->keyboard.keycode - ALLEGRO_KEY_1);
                break;
            case ALLEGRO_KEY_A:
                player_input->select_param = (player_input->select_param == 1) ? 0 : 1;
                break;
            case ALLEGRO_KEY_B:
                player_input->select_param = (player_input->select_param == 2) ? 0 : 2;
                break;
            case ALLEGRO_KEY_C:
                player_input->select_param = (player_input->select_param == 3) ? 0 : 3;
                break;
            case ALLEGRO_KEY_SPACE:
                shoot(arrow, player_input, shot_result);
                break;
            }
        }

        if (event->type == ALLEGRO_EVENT_MOUSE_BUTTON_DOWN && event->mouse.button == 1) {
            float mouse_x = (float)event->mouse.x;
            float mouse_y = (float)event->mouse.y;

            if (level->function_type == FUNC_NONE) {
                FunctionType selected = verification_mouse_click_function_type(mouse_x, mouse_y);
                if (selected != FUNC_NONE)
                    player_input->function_type = selected;
            }

            verification_mouse_click_params(font, player_input, mouse_x, mouse_y);

            int button = verification_mouse_click_buttons(mouse_x, mouse_y);
            switch (button) {
            case 1:
            case 2: {
                float step_in_tenths = (button == 1) ? 1.0f : -1.0f;
                if (player_input->select_param == 1)
                    player_input->a.value = roundf(player_input->a.value * 10.0f + step_in_tenths) / 10.0f;
                if (player_input->select_param == 2)
                    player_input->b.value = roundf(player_input->b.value * 10.0f + step_in_tenths) / 10.0f;
                if (player_input->select_param == 3)
                    player_input->c.value = roundf(player_input->c.value * 10.0f + step_in_tenths) / 10.0f;
                break;
            }
            case 3:
                shoot(arrow, player_input, shot_result);
                break;
            }
        }
    }  
}

static void playing_update(GameContext* ctx, LevelState* state,LevelDefinition* level, Arrow* arrow, const PlayerInput* input, PlayerSprite* player, float* sprite_timer, ShotResult* shot_result) {
    //ALÉM DE ATUALIZAR OS SPRITES, AGORA FAZ A VERIFICAÇÃO DA ANIMAÇÃO DE ATAQUE

    if (arrow->is_flying && player->already_attack == false && player->state == DEFAULT) {
        *sprite_timer = 0;
        player->state = ATTACK;
    }

    bool advance_frame = (*sprite_timer >= FPS / 4);

    if (advance_frame) {
        *sprite_timer = 0;
        if (level->target.total_sprites > 0) {
            level->target.current_sprite = (level->target.current_sprite + 1) % level->target.total_sprites;
        }

        if (player->state == DEFAULT) {
            player->current_sprite = (player->current_sprite + 1) % COLUMNS_ROBIN_RA_SPRITE;
        }
        else if (player->state == ATTACK) {
            if ((player->current_sprite + 1) % COLUMNS_ROBIN_RA_SPRITE == 1) {
                player->already_attack = true;
                player->state = DEFAULT;
            }
            else {
                player->current_sprite = (player->current_sprite + 1) % COLUMNS_ROBIN_RA_SPRITE;
            }
        }
    }
    (*sprite_timer)++;
    
    if (arrow->is_flying && player->already_attack) {
        *shot_result = check_shot_result(level, arrow->pos_x, arrow->pos_y);
        if (*shot_result == SHOT_IN_FLIGHT) {
            if (trail_counter < 400) {
                trail_count_x[trail_counter] = arrow->pos_x;
                trail_count_y[trail_counter] = arrow->pos_y;
                trail_counter++;
            }

            arrow->pos_x += arrow->vel;
            arrow->pos_y = calculate_trajectory(input->function_type, arrow->pos_x, input->a.value, input->b.value, input->c.value);
        }
        else {
        
            arrow->is_flying = false;
            player->already_attack = false;

            if (*shot_result == SHOT_HIT_TARGET) {
                state->current_score++;
                ctx->current_state = STATE_LEVEL_COMPLETE;
            }
            else {
                state->current_lives--;
                verification_game_state(ctx, state);
            }
        }
    }
}

//static void draw_box(CollisionArea area, ALLEGRO_COLOR color) {
//    al_draw_filled_rectangle(scale_to_screen_x(area.x_min), scale_to_screen_y(area.y_max),
//        scale_to_screen_x(area.x_max), scale_to_screen_y(area.y_min), color);
//}

static void playing_render(ALLEGRO_FONT* font, ALLEGRO_FONT* tittle, const LevelDefinition* level, PlayerSprite player, Arrow arrow, ShotResult shot_result, PlayerInput* input, LevelState state, bool already_level, ALLEGRO_BITMAP* arrow_sprites, ALLEGRO_BITMAP* princesa_sprite) {
    if (!already_level) {
        draw_explanation(font, &levels_context[level->function_type]);
        return;
    }

    ALLEGRO_COLOR c_white = al_map_rgb(255, 255, 255);
    ALLEGRO_COLOR c_red = al_map_rgb(250, 75, 75);
    ALLEGRO_COLOR c_green = al_map_rgb(50, 220, 50);

    al_clear_to_color(al_map_rgb(0, 0, 0));
    if (level->backgroud != NULL) {
        al_draw_scaled_bitmap(
            level->backgroud,
            0.0f, 0.0f,
            (float)al_get_bitmap_width(level->backgroud),
            (float)al_get_bitmap_height(level->backgroud),
            0.0f, 0.0f,
            (float)SCREEN_WIDTH, (float)SCREEN_HEIGHT,
            0
        );
    }
    render_axes(font);

    //if (level->backgroud == NULL) {
    //    for (int i = 0; i < level->obstacle_count; i++)
    //        draw_box(level->obstacles[i], al_map_rgb(105, 105, 105));
    //}

    //draw_box(level->target, al_map_rgb(240, 200, 20));
    draw_player(player);
    draw_target(level->target);
    if (level->score_necessary == 7) {
        draw_princess(princesa_sprite, 1135.0f, 320.0f, 80.0f, 80.0f, level->target.current_sprite, 6);
    }

    // DESENHA A TRILHA DE TRAJETORIA DA FLECHA
    ALLEGRO_COLOR c_trail = al_map_rgb(165, 195, 170);
    for (int i = 0; i < trail_counter - 1; i++) {
        al_draw_line(
            scale_to_screen_x(trail_count_x[i]), scale_to_screen_y(trail_count_y[i]),
            scale_to_screen_x(trail_count_x[i + 1]), scale_to_screen_y(trail_count_y[i + 1]),
            c_trail, 2.0f
        );
    }

    // Mira de pre-visualizacao
    if (!arrow.is_flying && input->function_type != FUNC_NONE && shot_result != SHOT_HIT_TARGET) {
        ALLEGRO_COLOR c_preview = al_map_rgb(255, 240, 150);

        for (float x = 0.0f; x <= 1.5f; x += 0.2f) {
            float y = calculate_trajectory(input->function_type, x, input->a.value, input->b.value, input->c.value);
            if (y < 0.0f || y > WORLD_MAX_Y)
                break;

            al_draw_filled_circle(scale_to_screen_x(x), scale_to_screen_y(y), 2.5f, c_preview);
        }
    }

    ALLEGRO_COLOR arrow_color = c_white;
    if (shot_result == SHOT_HIT_TARGET)
        arrow_color = c_green;
    else if (shot_result != SHOT_IN_FLIGHT)
        arrow_color = c_red;

    if ((arrow.is_flying || shot_result != SHOT_IN_FLIGHT) &&
        arrow.pos_x <= WORLD_MAX_X && arrow.pos_y >= 0.0f && arrow.pos_y <= WORLD_MAX_Y) {
        al_draw_filled_circle(scale_to_screen_x(arrow.pos_x), scale_to_screen_y(arrow.pos_y), 4.0f, arrow_color);
    }

    al_draw_text(font, c_white, SCREEN_WIDTH / 2, TOP_PANEL_HEIGHT + 10, ALLEGRO_ALIGN_CENTER, level->objective);
    if (shot_result == SHOT_HIT_TARGET)
        al_draw_text(font, c_green, SCREEN_WIDTH / 2, TOP_PANEL_HEIGHT + 28, ALLEGRO_ALIGN_CENTER, "Alvo acertado! [ENTER] Continuar");
    else if (shot_result == SHOT_HIT_OBSTACLE)
        al_draw_text(font, c_red, SCREEN_WIDTH / 2, TOP_PANEL_HEIGHT + 28, ALLEGRO_ALIGN_CENTER, "A flecha bateu no obstaculo.");
    else if (shot_result == SHOT_MISSED)
        al_draw_text(font, c_red, SCREEN_WIDTH / 2, TOP_PANEL_HEIGHT + 28, ALLEGRO_ALIGN_CENTER, "A flecha saiu do campo sem acertar.");
    else if (arrow.is_flying && arrow.pos_x == 0.0f)
        al_draw_text(font, c_white, SCREEN_WIDTH / 2, TOP_PANEL_HEIGHT + 28, ALLEGRO_ALIGN_CENTER, "Preparando disparo...");

    render_hud(level->title, input, font, tittle, state, input->function_type, level->function_type, arrow_sprites);
}

static void start_level(const LevelDefinition* level, LevelState* state, PlayerInput* input, Arrow* arrow, PlayerSprite* player, float* sprite_timer, ShotResult* shot_result) {
    //sempre zeramos o trail count;
    trail_counter = 0;


    FunctionParams a = { level->initial_a, false, 10, -1 };
    FunctionParams b = { level->initial_b, false, 10, -1 };
    FunctionParams c = { level->initial_c, false, 10, -1 };
    PlayerInput initial_input = { level->function_type, a, b, c, 0 };

    *input = initial_input;
    state->current_lives = LIVES;
    arrow->pos_x = 0.0f;
    arrow->pos_y = 0.0f;
    arrow->is_flying = false;
    player->position_Y = scale_to_screen_y(level->start_y) - player->height;
    player->already_attack = false;
    player->current_sprite = 0;
    player->state = DEFAULT;
    *sprite_timer = 0.0f;
    *shot_result = SHOT_IN_FLIGHT;
}

int main(void) {
    if (!al_init()) return 1;

    ALLEGRO_EVENT_QUEUE* event_queue = al_create_event_queue();
    ALLEGRO_DISPLAY* display = al_create_display(SCREEN_WIDTH, SCREEN_HEIGHT);
    ALLEGRO_TIMER* timer = al_create_timer(1.0 / FPS);

    al_init_primitives_addon();
    al_init_image_addon();
    al_init_font_addon();
    al_init_ttf_addon();
    al_install_keyboard();
    al_install_mouse();

    ALLEGRO_FONT* font = al_create_builtin_font();

    al_register_event_source(event_queue, al_get_keyboard_event_source());
    al_register_event_source(event_queue, al_get_mouse_event_source());
    al_register_event_source(event_queue, al_get_display_event_source(display));
    al_register_event_source(event_queue, al_get_timer_event_source(timer));

    ALLEGRO_FONT* font_menu = al_load_ttf_font("assets/fonts/PressStart2P-Regular.ttf", 12, 0);
    ALLEGRO_FONT* font_regular = al_load_ttf_font("assets/fonts/Silkscreen-Regular.ttf", 12, 0);
    ALLEGRO_FONT* font_bold = al_load_ttf_font("assets/fonts/Silkscreen-Bold.ttf", 12, 0);


    //LOAD DOS BACKGROUNDS DOS LEVELS
    ALLEGRO_BITMAP* background_tutorial = al_load_bitmap("assets/backgrounds/tutorial.png");
    levels[0].backgroud = al_load_bitmap("assets/backgrounds/level_1.png");
    levels[1].backgroud = al_load_bitmap("assets/backgrounds/level_2.png");
    levels[2].backgroud = al_load_bitmap("assets/backgrounds/level_3.png");
    levels[3].backgroud = al_load_bitmap("assets/backgrounds/level_4.png");
    levels[4].backgroud = al_load_bitmap("assets/backgrounds/level_5.png");
    levels[5].backgroud = al_load_bitmap("assets/backgrounds/level_6.png");
    levels[6].backgroud = al_load_bitmap("assets/backgrounds/level_7.png");
    levels[7].backgroud = al_load_bitmap("assets/backgrounds/level_8.png");



    //LOAD DOS SPRITES
    ALLEGRO_BITMAP* arrow_sprites = al_load_bitmap("assets/sprites/flechas.png");
    ALLEGRO_BITMAP* robin_sprite = al_load_bitmap("assets/sprites/robin_ra.png");
    ALLEGRO_BITMAP* mosca_sprite = al_load_bitmap("assets/sprites/mosca.png");
    ALLEGRO_BITMAP* caracol_sprite = al_load_bitmap("assets/sprites/caracol.png");
    ALLEGRO_BITMAP* vagalume_sprite = al_load_bitmap("assets/sprites/vagalume.png");
    ALLEGRO_BITMAP* cogumelo_sprite = al_load_bitmap("assets/sprites/cogumelo.png");
    ALLEGRO_BITMAP* planta_sprite = al_load_bitmap("assets/sprites/planta_carnivora.png");
    ALLEGRO_BITMAP* guard_sprite = al_load_bitmap("assets/sprites/sapo_guarda.png");
    ALLEGRO_BITMAP* boss_sprite = al_load_bitmap("assets/sprites/boss.png");
    ALLEGRO_BITMAP* princesa_sprite = al_load_bitmap("assets/sprites/princesa.png");

    levels[0].target.collision_sprite = mosca_sprite;
    levels[1].target.collision_sprite = caracol_sprite;
    levels[2].target.collision_sprite = vagalume_sprite;
    levels[3].target.collision_sprite = cogumelo_sprite;
    levels[4].target.collision_sprite = planta_sprite;
    levels[5].target.collision_sprite = guard_sprite;
    levels[6].target.collision_sprite = boss_sprite;
    levels[7].target.collision_sprite = boss_sprite;

    PlayerSprite robin_ra = { robin_sprite, WORLD_BASE_X - 72.0f, WORLD_BASE_Y - 64.0f, 64.0f, 64.0f, false, 0, DEFAULT };

    GameContext game_context = { STATE_MENU, 7, true };
    int current_level = 0;
    LevelState level_state = { LIVES, 0 };
    PlayerInput player_input = { 0 };

    float sprite_timer = 0.0f;
    Arrow arrow = { 0.0f, 0.0f, 0.05f, 25.0f, 50.0f, false };
    ShotResult shot_result = SHOT_IN_FLIGHT;

    bool redraw = true;
    bool already_state_levels = false;

    int selected_option_menu = 1;
    int selected_level_complete_menu = 1;
    int selected_game_win_menu = 1;
    int selected_game_over_menu = 1;

    float mouse_position_x = 0.0;
    float mouse_position_y = 0.0;

    al_start_timer(timer);

    while (game_context.is_running && game_context.current_state != STATE_EXIT) {
        ALLEGRO_EVENT event;
        al_wait_for_event(event_queue, &event);

        if (event.type == ALLEGRO_EVENT_DISPLAY_CLOSE) {
            game_context.is_running = false;
            break;
        }

        if (event.type == ALLEGRO_EVENT_MOUSE_AXES && game_context.current_state == STATE_SELECTION) {
            mouse_position_x = (float)event.mouse.x;
            mouse_position_y = (float)event.mouse.y;
            redraw = true;
        }

        GameState previous_state = game_context.current_state;
        switch (previous_state) {
        case STATE_MENU:
            menu_process_events(&event, &game_context, font_bold, font_menu, &selected_option_menu, mouse_position_x, mouse_position_y);
            break;
        case STATE_TUTORIAL:
            tutorial_process_events(&event, &game_context);
            break;
        case STATE_SELECTION:
            selection_process_events(&event, &game_context);

            if (event.type == ALLEGRO_EVENT_MOUSE_BUTTON_DOWN && event.mouse.button == 1) {
                float mouse_x = (float)event.mouse.x;
                float mouse_y = (float)event.mouse.y;
                int select_verification_click = verificate_click(mouse_x, mouse_y, game_context.score);

                if (select_verification_click != NONE) {
                    current_level = select_verification_click;
                    game_context.current_state = STATE_PLAYING;
                }
            }
            break;
        case STATE_GAME_WIN:
            game_win_process_events(&event, &game_context, &level_state, &selected_game_win_menu);
            break;
        case STATE_PLAYING:
            playing_process_events(&event, &game_context, &levels[current_level], &arrow, &shot_result, &player_input, font_regular, &already_state_levels);
            break;
        case STATE_LEVEL_COMPLETE:
            level_complete_process_events(&event, &game_context, font_bold, font_menu, &current_level, &selected_level_complete_menu, mouse_position_x, mouse_position_y);
            break;
        case STATE_GAME_OVER:
            game_over_process_events(&event, &game_context, &level_state, font_bold, font_menu, &selected_game_over_menu, mouse_position_x, mouse_position_y);
            break;
        default:
            break;
        }

        if (previous_state != game_context.current_state) {
            redraw = true;
            if (game_context.current_state == STATE_PLAYING) {
                if (previous_state == STATE_GAME_WIN) {
                    current_level = 0;
                    level_state.current_score = 0;
                    /// ao inves de zerar vamos pensar em colocar alguma imagem do robin_ra com a princesa
                }
                if (previous_state != STATE_GAME_OVER) {
                    already_state_levels = false;
                }
                start_level(&levels[current_level], &level_state, &player_input, &arrow, &robin_ra, &sprite_timer, &shot_result);
            }
        }

        if (event.type == ALLEGRO_EVENT_TIMER) {
            redraw = true;
            if (game_context.current_state == STATE_PLAYING)
                playing_update(&game_context, &level_state, &levels[current_level], &arrow, &player_input, &robin_ra, &sprite_timer, &shot_result);
        }

        if (redraw && al_is_event_queue_empty(event_queue)) {
            redraw = false;

            switch (game_context.current_state) {
            case STATE_MENU:
                menu_render(font_bold, font_menu, selected_option_menu);
                break;
            case STATE_TUTORIAL:
                tutorial_render(background_tutorial);
                break;
            case STATE_SELECTION:
                select_level_render(font_menu, game_context, mouse_position_x, mouse_position_y);
                break;
            case STATE_PLAYING:
                playing_render(font_regular, font_bold, &levels[current_level], robin_ra, arrow, shot_result, &player_input, level_state, already_state_levels, arrow_sprites, princesa_sprite);
                break;
            case STATE_LEVEL_COMPLETE:
                //ajustar aqui
                level_complete_render(font_bold, font_menu, selected_level_complete_menu);
                break;
            case STATE_GAME_WIN:
                game_win_render(font_bold, font_menu, selected_game_win_menu, level_state.current_score);
                break;
            case STATE_GAME_OVER:
                game_over_render(font_bold, font_menu, selected_game_over_menu);
                break;
            default:
                break;
            }
            al_flip_display();
        }
    }


    for (int i = 0; i < levels_count; i++) {
        al_destroy_bitmap(levels[i].backgroud);
    }
    al_destroy_bitmap(background_tutorial);
    al_destroy_bitmap(arrow_sprites);
    al_destroy_bitmap(robin_sprite);
    al_destroy_bitmap(mosca_sprite);
    al_destroy_bitmap(caracol_sprite);
    al_destroy_bitmap(vagalume_sprite);
    al_destroy_bitmap(cogumelo_sprite);
    al_destroy_bitmap(planta_sprite);
    al_destroy_bitmap(guard_sprite);
    al_destroy_bitmap(boss_sprite);
    al_destroy_bitmap(princesa_sprite);
    al_destroy_font(font);
    al_destroy_font(font_regular);
    al_destroy_font(font_bold);
    al_destroy_font(font_menu);
    al_destroy_timer(timer);
    al_destroy_display(display);
    al_destroy_event_queue(event_queue);
    al_shutdown_primitives_addon();

    return 0;
}