#include <stdbool.h>

#include "hud.h"
#include "game_config.h"
#include "game_state.h"
#include <allegro5/allegro.h>
#include <allegro5/allegro_primitives.h>
#include <allegro5/allegro_font.h>

void render_hud(const char* title_level, PlayerInput* player_input, ALLEGRO_FONT* font, ALLEGRO_FONT* tittle, LevelState state, FunctionType function_type, FunctionType required_function, ALLEGRO_BITMAP* arrow_sprites, ALLEGRO_BITMAP* background) {

	ALLEGRO_COLOR c_black_green = al_map_rgb(45, 65, 58);
	ALLEGRO_COLOR c_green = al_map_rgb(36, 62, 48);
	ALLEGRO_COLOR c_yellow = al_map_rgb(235, 195, 55);
	ALLEGRO_COLOR c_white = al_map_rgb(255, 255, 255);
	ALLEGRO_COLOR c_selected = al_map_rgb(235, 195, 55);
	ALLEGRO_COLOR c_disabled = al_map_rgb(110, 110, 110);

	// TOP_PANEL

	float top_font_y = (TOP_PANEL_HEIGHT / 2.0f) - al_get_font_line_height(font) / 2.0f;

	al_draw_filled_rectangle(0, 0, SCREEN_WIDTH, TOP_PANEL_HEIGHT, c_black_green);
	al_draw_line(0, TOP_PANEL_HEIGHT, SCREEN_WIDTH, TOP_PANEL_HEIGHT, c_yellow, 3.0f);

	// PAINEL DE DISPAROS
	float shots_x1 = SCREEN_WIDTH * 0.035f;
	float shots_x2 = SCREEN_WIDTH * 0.18f;
	float y1 = TOP_PANEL_HEIGHT * 0.20f;
	float y2 = TOP_PANEL_HEIGHT * 0.80f;

	al_draw_filled_rectangle(shots_x1, y1, shots_x2, y2, c_green);
	al_draw_rectangle(shots_x1, y1, shots_x2, y2, c_yellow, 1);
	al_draw_textf(font, c_white, (shots_x1 + shots_x2) / 2.0f, top_font_y, ALLEGRO_ALIGN_CENTER, "Disparos: %d", state.current_lives);

	// TITULO DA FASE
	al_draw_textf(tittle, c_yellow, SCREEN_WIDTH / 2.0f, top_font_y, ALLEGRO_ALIGN_CENTER, "%s", title_level);

	// PONTUACAO
	float score_x1 = SCREEN_WIDTH * 0.82f;
	float score_x2 = SCREEN_WIDTH * 0.965f;

	al_draw_filled_rectangle(score_x1, y1, score_x2, y2, c_green);
	al_draw_rectangle(score_x1, y1, score_x2, y2, c_yellow, 1);
	al_draw_textf(font, c_white, (score_x1 + score_x2) / 2.0f, top_font_y, ALLEGRO_ALIGN_CENTER, "Pontuação: %d", state.current_score);


	int panel_y = SCREEN_HEIGHT - BOTTOM_PANEL_HEIGHT;
	float params_and_text_functions_x = SCREEN_WIDTH / 1.6;

	if (background != NULL) {
		float bg_w = (float)al_get_bitmap_width(background);
		float bg_h = (float)al_get_bitmap_height(background);
		al_draw_scaled_bitmap(background,0.0f, 0.0f, bg_w, bg_h,0.0f, (float)panel_y, (float)SCREEN_WIDTH, (float)BOTTOM_PANEL_HEIGHT,0);
	}
	else {
		al_draw_filled_rectangle(0, panel_y, SCREEN_WIDTH, SCREEN_HEIGHT, c_black_green);
		al_draw_line(0, panel_y, SCREEN_WIDTH, panel_y, c_yellow, 3.0f);
	}

	float param_min_x = SCREEN_WIDTH * 0.62f;
	float param_max_x = SCREEN_WIDTH * 0.82f;

	float param_between = (param_min_x + param_max_x) / 2;

	switch (function_type)
	{
	case FUNC_NONE:
		al_draw_textf(font, c_white, param_between, panel_y + (SCREEN_HEIGHT * 0.015), ALLEGRO_ALIGN_CENTER, "Escolha uma função");
		break;
	case FUNC_LINEAR:
		al_draw_textf(font, c_selected, param_between, panel_y + (SCREEN_HEIGHT * 0.015), ALLEGRO_ALIGN_CENTER, "f(x) = ax + b");
		break;
	case FUNC_QUADRATIC:
		al_draw_textf(font, c_selected, param_between, panel_y + (SCREEN_HEIGHT * 0.015), ALLEGRO_ALIGN_CENTER, "f(x) = ax² + bx + c");
		break;
	case FUNC_EXPONENTIAL:
		al_draw_textf(font, c_selected, param_between, panel_y + (SCREEN_HEIGHT * 0.015), ALLEGRO_ALIGN_CENTER, "f(x) = a · b^x + c");
		break;
	case FUNC_LOGARITHMIC:
		al_draw_textf(font, c_selected, param_between, panel_y + (SCREEN_HEIGHT * 0.015), ALLEGRO_ALIGN_CENTER, "f(x) = a · ln(bx + 1) + c");
		break;
	case FUNC_SINUSOIDAL:
		al_draw_textf(font, c_selected, param_between, panel_y + (SCREEN_HEIGHT * 0.015), ALLEGRO_ALIGN_CENTER, "f(x) = a · sen(bx) + c");
		break;
	}

	ALLEGRO_COLOR color_a = player_input->a.disabled ? c_disabled : c_yellow;
	ALLEGRO_COLOR color_b = player_input->b.disabled ? c_disabled : c_yellow;
	ALLEGRO_COLOR color_c = player_input->c.disabled ? c_disabled : c_yellow;


	// PARAMETROS DA FUNCAO

	float param_height = SCREEN_HEIGHT * 0.035f;
	float param_letter_width = SCREEN_WIDTH * 0.02f;

	float param_y_a = panel_y + SCREEN_HEIGHT * 0.06f;
	float param_y_b = panel_y + SCREEN_HEIGHT * 0.11f;
	float param_y_c = panel_y + SCREEN_HEIGHT * 0.16f;

	float font_center_y;

	float letter_x2 = param_min_x + param_letter_width;

	// PARAMETRO A
	bool selected_a = (player_input->select_param == 1);

	float a_y = param_y_a + param_height;
	font_center_y = ((param_y_a + a_y) / 2.0f) - al_get_font_line_height(font) / 2.0f;

	al_draw_filled_rectangle(param_min_x, param_y_a, param_max_x, a_y, c_green);
	al_draw_rectangle(param_min_x, param_y_a, param_max_x, a_y, color_a, selected_a ? 3.0f : 2.0f);
	al_draw_filled_rectangle(param_min_x, param_y_a, letter_x2, a_y, color_a);

	al_draw_text(font, c_black_green, (param_min_x + letter_x2) / 2.0f, font_center_y, ALLEGRO_ALIGN_CENTER, "A");
	al_draw_textf(font, selected_a ? c_selected : c_white, param_between, font_center_y, ALLEGRO_ALIGN_CENTER, player_input->a.disabled ? "%.1f (fixo)" : "%.1f", player_input->a.value);

	// PARAMETRO B
	bool selected_b = (player_input->select_param == 2);

	float b_y = param_y_b + param_height;
	font_center_y = ((param_y_b + b_y) / 2.0f) - al_get_font_line_height(font) / 2.0f;

	al_draw_filled_rectangle(param_min_x, param_y_b, param_max_x, b_y, c_green);
	al_draw_rectangle(param_min_x, param_y_b, param_max_x, b_y, color_b, selected_b ? 3.0f : 2.0f);
	al_draw_filled_rectangle(param_min_x, param_y_b, letter_x2, b_y, color_b);

	al_draw_text(font, c_black_green, (param_min_x + letter_x2) / 2.0f, font_center_y, ALLEGRO_ALIGN_CENTER, "B");
	al_draw_textf(font, selected_b ? c_selected : c_white, param_between, font_center_y, ALLEGRO_ALIGN_CENTER, player_input->b.disabled ? "%.1f (fixo)" : "%.1f", player_input->b.value);

	// PARAMETRO C

	bool selected_c = (player_input->select_param == 3);

	float c_y = param_y_c + param_height;
	font_center_y = ((param_y_c + c_y) / 2.0f) - al_get_font_line_height(font) / 2.0f;

	al_draw_filled_rectangle(param_min_x, param_y_c, param_max_x, c_y, c_green);
	al_draw_rectangle(param_min_x, param_y_c, param_max_x, c_y, color_c, selected_c ? 3.0f : 2.0f);
	al_draw_filled_rectangle(param_min_x, param_y_c, letter_x2, c_y, color_c);

	al_draw_text(font, c_black_green , (param_min_x + letter_x2) / 2.0f, font_center_y, ALLEGRO_ALIGN_CENTER, "C");
	al_draw_textf(font, selected_c ? c_selected : c_white, param_between, font_center_y, ALLEGRO_ALIGN_CENTER, player_input->c.disabled ? "%.1f (fixo)" : "%.1f", player_input->c.value);

	float rect_btn_min_x = SCREEN_WIDTH * 0.85f;
	float rect_btn_max_x = SCREEN_WIDTH * 0.95f;

	float btn_center_x = (rect_btn_min_x + rect_btn_max_x) / 2.0f;
	float font_h = al_get_font_line_height(font) / 2.0f;

	al_draw_filled_rectangle(rect_btn_min_x, param_y_a, rect_btn_max_x, param_y_a + param_height, c_green);
	al_draw_rectangle(rect_btn_min_x, param_y_a, rect_btn_max_x, param_y_a + param_height, c_yellow, 2.0f);
	al_draw_text(font, c_yellow, btn_center_x, ((param_y_a + param_y_a + param_height) / 2.0f) - font_h, ALLEGRO_ALIGN_CENTER, "+");

	al_draw_filled_rectangle(rect_btn_min_x, param_y_b, rect_btn_max_x, param_y_b + param_height, c_green);
	al_draw_rectangle(rect_btn_min_x, param_y_b, rect_btn_max_x, param_y_b + param_height, c_yellow, 2.0f);
	al_draw_text(font, c_yellow, btn_center_x, ((param_y_b + param_y_b + param_height) / 2.0f) - font_h, ALLEGRO_ALIGN_CENTER, "-");

	al_draw_filled_rectangle(rect_btn_min_x, param_y_c, rect_btn_max_x, param_y_c + param_height, c_green);
	al_draw_rectangle(rect_btn_min_x, param_y_c, rect_btn_max_x, param_y_c + param_height, c_yellow, 2.0f);
	al_draw_text(font, c_yellow, btn_center_x, ((param_y_c + param_y_c + param_height) / 2.0f) - font_h, ALLEGRO_ALIGN_CENTER, "DISPARAR");

	float rect_functions_min_y = panel_y + (SCREEN_HEIGHT * 0.05);
	float rect_functions_max_y = panel_y + (SCREEN_HEIGHT * 0.16);
	float letter_functions_y = panel_y + (SCREEN_HEIGHT * 0.02);

	ALLEGRO_COLOR color_linear = (required_function == FUNC_NONE || required_function == FUNC_LINEAR) ? c_white : c_disabled;
	ALLEGRO_COLOR color_quadratic = (required_function == FUNC_NONE || required_function == FUNC_QUADRATIC) ? c_white : c_disabled;
	ALLEGRO_COLOR color_exponential = (required_function == FUNC_NONE || required_function == FUNC_EXPONENTIAL) ? c_white : c_disabled;
	ALLEGRO_COLOR color_logarithmic = (required_function == FUNC_NONE || required_function == FUNC_LOGARITHMIC) ? c_white : c_disabled;
	ALLEGRO_COLOR color_sinusoidal = (required_function == FUNC_NONE || required_function == FUNC_SINUSOIDAL) ? c_white : c_disabled;

	color_linear = (function_type == FUNC_LINEAR) ? c_selected : color_linear;
	color_quadratic = (function_type == FUNC_QUADRATIC) ? c_selected : color_quadratic;
	color_exponential = (function_type == FUNC_EXPONENTIAL) ? c_selected : color_exponential;
	color_logarithmic = (function_type == FUNC_LOGARITHMIC) ? c_selected : color_logarithmic;
	color_sinusoidal = (function_type == FUNC_SINUSOIDAL) ? c_selected : color_sinusoidal;

	al_draw_text(font, color_linear, SCREEN_WIDTH * 0.09, letter_functions_y, ALLEGRO_ALIGN_CENTER, "LINEAR");
	al_draw_text(font, color_quadratic, SCREEN_WIDTH * 0.20, letter_functions_y, ALLEGRO_ALIGN_CENTER, "QUADRÁTICA");
	al_draw_text(font, color_exponential, SCREEN_WIDTH * 0.31, letter_functions_y, ALLEGRO_ALIGN_CENTER, "EXPONENCIAL");
	al_draw_text(font, color_logarithmic, SCREEN_WIDTH * 0.42, letter_functions_y, ALLEGRO_ALIGN_CENTER, "LOGARÍTMICA");
	al_draw_text(font, color_sinusoidal, SCREEN_WIDTH * 0.53, letter_functions_y, ALLEGRO_ALIGN_CENTER, "SENOIDAL");


	float sprite_width = (float)al_get_bitmap_width(arrow_sprites);
	float sprite_height = (float)al_get_bitmap_height(arrow_sprites) / 5.0f;
	float rect_height = rect_functions_max_y - rect_functions_min_y;

	float x1_min = SCREEN_WIDTH * 0.05f;
	float x1_max = SCREEN_WIDTH * 0.13f;
	al_draw_filled_rectangle(x1_min, rect_functions_min_y, x1_max, rect_functions_max_y, color_linear);
	al_draw_scaled_bitmap(arrow_sprites,
		0, 0 * sprite_height, sprite_width, sprite_height,
		x1_min + 2, rect_functions_min_y + 2, (x1_max - x1_min) - 4, rect_height - 4, 0);

	float x2_min = SCREEN_WIDTH * 0.16f;
	float x2_max = SCREEN_WIDTH * 0.24f;
	al_draw_filled_rectangle(x2_min, rect_functions_min_y, x2_max, rect_functions_max_y, color_quadratic);
	al_draw_scaled_bitmap(arrow_sprites,
		0, 1 * sprite_height, sprite_width, sprite_height,
		x2_min + 2, rect_functions_min_y + 2, (x2_max - x2_min) - 4, rect_height - 4, 0);


	float x3_min = SCREEN_WIDTH * 0.27f;
	float x3_max = SCREEN_WIDTH * 0.35f;
	al_draw_filled_rectangle(x3_min, rect_functions_min_y, x3_max, rect_functions_max_y, color_exponential);
	al_draw_scaled_bitmap(arrow_sprites,
		0, 2 * sprite_height, sprite_width, sprite_height,
		x3_min + 2, rect_functions_min_y + 2, (x3_max - x3_min) - 4, rect_height - 4, 0);

	float x4_min = SCREEN_WIDTH * 0.38;
	float x4_max = SCREEN_WIDTH * 0.46;
	al_draw_filled_rectangle(x4_min, rect_functions_min_y, x4_max, rect_functions_max_y, color_logarithmic);
	al_draw_scaled_bitmap(arrow_sprites,
		0, 3 * sprite_height, sprite_width, sprite_height,
		x4_min + 2, rect_functions_min_y + 2, (x4_max - x4_min) - 4, rect_height - 4, 0);

	float x5_min = SCREEN_WIDTH * 0.49;
	float x5_max = SCREEN_WIDTH * 0.57;
	al_draw_filled_rectangle(x5_min, rect_functions_min_y, x5_max, rect_functions_max_y, color_sinusoidal);
	al_draw_scaled_bitmap(arrow_sprites,
		0, 4 * sprite_height, sprite_width, sprite_height,
		x5_min + 2, rect_functions_min_y + 2, (x5_max - x5_min) - 4, rect_height - 4, 0);
}

FunctionType verification_mouse_click_function_type(float mouse_x, float mouse_y) {
	float height_min = (SCREEN_HEIGHT - BOTTOM_PANEL_HEIGHT) + (SCREEN_HEIGHT * 0.05);
	float height_max = (SCREEN_HEIGHT - BOTTOM_PANEL_HEIGHT) + (SCREEN_HEIGHT * 0.16);

	if ((mouse_x > SCREEN_WIDTH * 0.05 && mouse_x < SCREEN_WIDTH * 0.13) && (mouse_y > height_min && mouse_y < height_max))
		return FUNC_LINEAR;
	if ((mouse_x > SCREEN_WIDTH * 0.16 && mouse_x < SCREEN_WIDTH * 0.24) && (mouse_y > height_min && mouse_y < height_max))
		return FUNC_QUADRATIC;
	if ((mouse_x > SCREEN_WIDTH * 0.27 && mouse_x < SCREEN_WIDTH * 0.35) && (mouse_y > height_min && mouse_y < height_max))
		return FUNC_EXPONENTIAL;
	if ((mouse_x > SCREEN_WIDTH * 0.38 && mouse_x < SCREEN_WIDTH * 0.46) && (mouse_y > height_min && mouse_y < height_max))
		return FUNC_LOGARITHMIC;
	if ((mouse_x > SCREEN_WIDTH * 0.49 && mouse_x < SCREEN_WIDTH * 0.57) && (mouse_y > height_min && mouse_y < height_max))
		return FUNC_SINUSOIDAL;

	return FUNC_NONE;
}

int verification_mouse_click_buttons(float mouse_x, float mouse_y) {

	/*
	0 = Nothing happen
	1 = Sum
	2 = Sub
	3 = Fire
	*/

	int panel_y = SCREEN_HEIGHT - BOTTOM_PANEL_HEIGHT;

	float rect_btn_min_x = SCREEN_WIDTH * 0.85f;
	float rect_btn_max_x = SCREEN_WIDTH * 0.95f;

	float param_height = SCREEN_HEIGHT * 0.035f;

	float param_y_a = panel_y + SCREEN_HEIGHT * 0.06f;
	float param_y_b = panel_y + SCREEN_HEIGHT * 0.11f;
	float param_y_c = panel_y + SCREEN_HEIGHT * 0.16f;

	if ((mouse_x > rect_btn_min_x && mouse_x < rect_btn_max_x) && (mouse_y > param_y_a && mouse_y < param_y_a + param_height))
		return 1;
	if ((mouse_x > rect_btn_min_x && mouse_x < rect_btn_max_x) && (mouse_y > param_y_b && mouse_y < param_y_b + param_height))
		return 2;
	if ((mouse_x > rect_btn_min_x && mouse_x < rect_btn_max_x) & (mouse_y > param_y_c && mouse_y < param_y_c + param_height))
		return 3;

	return 0;
}

void toggle_parameter_selection(PlayerInput* input, const FunctionParams* param, int selection) {
	if (!param->disabled)
		input->select_param = input->select_param == selection ? 0 : selection;
}

void verification_mouse_click_params(ALLEGRO_FONT* font, PlayerInput* player_input, float mouse_x, float mouse_y) {
	int panel_y = SCREEN_HEIGHT - BOTTOM_PANEL_HEIGHT;

	//coordenadas do render hub
	float param_min_x = SCREEN_WIDTH * 0.62f;
	float param_max_x = SCREEN_WIDTH * 0.82f;
	float param_height = SCREEN_HEIGHT * 0.035f;

	float param_y_a = panel_y + SCREEN_HEIGHT * 0.06f;
	float param_y_b = panel_y + SCREEN_HEIGHT * 0.11f;
	float param_y_c = panel_y + SCREEN_HEIGHT * 0.16f;


	float a_y2 = param_y_a + param_height;
	if (mouse_x >= param_min_x && mouse_x <= param_max_x &&
		mouse_y >= param_y_a && mouse_y <= a_y2) {
		toggle_parameter_selection(player_input, &player_input->a, 1);
	}

	float b_y2 = param_y_b + param_height;
	if (mouse_x >= param_min_x && mouse_x <= param_max_x &&
		mouse_y >= param_y_b && mouse_y <= b_y2) {
		toggle_parameter_selection(player_input, &player_input->b, 2);
	}

	float c_y2 = param_y_c + param_height;
	if (mouse_x >= param_min_x && mouse_x <= param_max_x &&
		mouse_y >= param_y_c && mouse_y <= c_y2) {
		toggle_parameter_selection(player_input, &player_input->c, 3);
	}
}

void render_axes(ALLEGRO_FONT* font) {
	ALLEGRO_COLOR c_white = al_map_rgb(255, 255, 255);
	ALLEGRO_COLOR c_grid = al_map_rgb(42, 85, 54);

	// GRADE
	/*for (int i = 1; i <= WORLD_MAX_X; i++) {
		float sx = scale_to_screen_x((float)i);
		al_draw_line(sx, scale_to_screen_y(0), sx, scale_to_screen_y(WORLD_MAX_Y), c_grid, 1.0f);
	}
	for (int j = 1; j <= WORLD_MAX_Y; j++) {
		float sy = scale_to_screen_y((float)j);
		al_draw_line(scale_to_screen_x(0), sy, scale_to_screen_x(WORLD_MAX_X), sy, c_grid, 1.0f);
	}*/

	//DESENHANDO EIXO X
	al_draw_line(scale_to_screen_x(0), scale_to_screen_y(0), scale_to_screen_x(WORLD_MAX_X), scale_to_screen_y(0), c_white, 2.0f);
	for (int i = 1; i <= WORLD_MAX_X; i++) {
		float sx = scale_to_screen_x((float)i);
		al_draw_line(sx, scale_to_screen_y(0) - 4, sx, scale_to_screen_y(0) + 4, c_white, 1.5f);
		al_draw_textf(font, c_white, sx, scale_to_screen_y(0) - 15, ALLEGRO_ALIGN_RIGHT, "%d", i);
	}
	al_draw_text(font, c_white, scale_to_screen_x(WORLD_MAX_X), scale_to_screen_y(0) - 28, ALLEGRO_ALIGN_RIGHT, "X");

	//DESENHANDO EIXO Y
	for (int j = 1; j <= WORLD_MAX_Y; j++) {
		float sy = scale_to_screen_y((float)j);
		al_draw_line(scale_to_screen_x(0) - 4, sy, scale_to_screen_x(0) + 4, sy, c_white, 1.5f);
		al_draw_textf(font, c_white, scale_to_screen_x(0) - 8, sy, ALLEGRO_ALIGN_RIGHT, "%d", j);
	}
	al_draw_line(scale_to_screen_x(0), scale_to_screen_y(0), scale_to_screen_x(0), scale_to_screen_y(WORLD_MAX_Y), c_white, 2.0f);
	al_draw_text(font, c_white, scale_to_screen_x(0) + 8, scale_to_screen_y(WORLD_MAX_Y), ALLEGRO_ALIGN_LEFT, "Y");


	al_draw_text(font, c_white, scale_to_screen_x(0) + 6, scale_to_screen_y(0) - 15, ALLEGRO_ALIGN_LEFT, "0");
}
