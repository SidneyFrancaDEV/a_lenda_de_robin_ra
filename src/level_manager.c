#include "../include/level_manager.h"
#include "../include/game_config.h"
#include  <allegro5/allegro_primitives.h>

#define ARRAY_COUNT(array) ((int)(sizeof(array) / sizeof((array)[0])))

static const CollisionArea level_1_obstacles[] = {
	{ .x_min = 5.8f, .y_min = 0.0f, .x_max = 8.5f, .y_max = 2.1f },
	{ .x_min = 5.5f, .y_min = 6.6f, .x_max = 11.5f, .y_max = 9.0f }
};

static const CollisionArea level_2_obstacles[] = {
	{ .x_min = 7.0f, .y_min = 0.0f, .x_max = 9.1f, .y_max = 5.5f },
	{ .x_min = 13.8f, .y_min = 5.2f, .x_max = 16.0f, .y_max = 9.0f }
};

static const CollisionArea level_3_obstacles[] = {
	{ .x_min = 6.1f, .y_min = 4.1f, .x_max = 7.2f, .y_max = 9.0f },
	{ .x_min = 7.2f, .y_min = 3.2f, .x_max = 8.6f, .y_max = 9.0f },
	{ .x_min = 8.6f, .y_min = 4.9f, .x_max = 10.6f, .y_max = 9.0f },
	{ .x_min = 9.9f, .y_min = 0.0f, .x_max = 12.3f, .y_max = 2.3f },
	{ .x_min = 12.3f, .y_min = 0.0f, .x_max = 14.1f, .y_max = 3.6f }
};

static const CollisionArea level_4_obstacles[] = {
	{ .x_min = 2.2f, .y_min = 0.0f, .x_max = 4.0f, .y_max = 5.2f },
	{ .x_min = 10.0f, .y_min = 8.2f, .x_max = 16.0f, .y_max = 9.0f },
	{ .x_min = 11.5f, .y_min = 7.4f, .x_max = 13.8f, .y_max = 8.2f },
	{ .x_min = 14.5f, .y_min = 7.9f, .x_max = 16.0f, .y_max = 8.2f },
	{ .x_min = 14.3f, .y_min = 0.0f, .x_max = 16.0f, .y_max = 5.4f }
};

static const CollisionArea level_5_obstacles[] = {
	{ .x_min = 4.1f, .y_min = 0.0f, .x_max = 5.0f, .y_max = 4.0f },
	{ .x_min = 7.5f, .y_min = 4.8f, .x_max = 9.2f, .y_max = 9.0f },
	{ .x_min = 7.8f, .y_min = 3.6f, .x_max = 8.7f, .y_max = 4.8f },
	{ .x_min = 11.3f, .y_min = 0.0f, .x_max = 12.2f, .y_max = 4.0f },
	{ .x_min = 13.8f, .y_min = 3.5f, .x_max = 16.0f, .y_max = 4.5f }
};

static const CollisionArea level_6_obstacles[] = {
	{ .x_min = 4.6f, .y_min = 0.0f, .x_max = 8.4f, .y_max = 4.7f },
	{ .x_min = 9.0f, .y_min = 8.3f, .x_max = 16.0f, .y_max = 9.0f },
	{ .x_min = 10.0f, .y_min = 7.9f, .x_max = 11.2f, .y_max = 8.3f },
	{ .x_min = 13.7f, .y_min = 0.0f, .x_max = 16.0f, .y_max = 3.6f }
};

static const CollisionArea level_7_obstacles[] = {
	{ .x_min = 7.3f, .y_min = 0.0f, .x_max = 8.9f, .y_max = 5.0f },
	{ .x_min = 10.0f, .y_min = 7.8f, .x_max = 16.0f, .y_max = 9.0f },
	{ .x_min = 12.2f, .y_min = 6.2f, .x_max = 14.0f, .y_max = 7.8f },
	{ .x_min = 14.8f, .y_min = 6.0f, .x_max = 16.0f, .y_max = 7.8f },
	{ .x_min = 13.8f, .y_min = 0.0f, .x_max = 16.0f, .y_max = 2.7f }
};

static const CollisionArea level_8_obstacles[] = {
	{ .x_min = 3.2f, .y_min = 0.0f, .x_max = 5.0f, .y_max = 4.35f },
	{ .x_min = 6.2f, .y_min = 7.6f, .x_max = 9.7f, .y_max = 9.0f },
	{ .x_min = 9.2f, .y_min = 0.0f, .x_max = 11.9f, .y_max = 3.4f },
	{ .x_min = 12.7f, .y_min = 0.0f, .x_max = 16.0f, .y_max = 4.2f }
};

// A ordem desse cara define a ordem dos niveis.
LevelDefinition levels[] = {
	{
		.title = "POSTO DA LAGOA",
		.objective = "Passe entre a pedra e o galho.",
		.function_type = FUNC_LINEAR,
		.initial_a = 0.0f,
		.initial_b = 1.4f,
		.initial_c = 0.0f,
		.target = {
			.x = 12.5f,
			.y = 6.0f,
			.width = 64.0f,
			.height = 64.0f,
			.current_sprite = 0,
			.total_sprites = 7,
			.collision_sprite = NULL
		},
		.obstacles = level_1_obstacles,
		.obstacle_count = ARRAY_COUNT(level_1_obstacles),
		.score_necessary = 0,
		.start_y = 1.4f,
		.backgroud = NULL
	},
	{
		.title = "CLAREIRA DAS PEDRAS MUSGOSAS",
		.objective = "Contorne o monólito com uma parábola.",
		.function_type = FUNC_QUADRATIC,
		.initial_a = 0.0f,
		.initial_b = 0.5f,
		.initial_c = 2.4f,
		.target = {
			.x = 14.4f,
			.y = 2.8f,
			.width = 64.0f,
			.height = 64.0f,
			.current_sprite = 0,
			.total_sprites = 6,
			.collision_sprite = NULL
		},
		.obstacles = level_2_obstacles,
		.obstacle_count = ARRAY_COUNT(level_2_obstacles),
		.score_necessary = 1,
		.start_y = 2.4f,
		.backgroud = NULL
	},
	{
		.title = "TUNEL DAS RAIZES BAIXAS",
		.objective = "Passe por baixo das raízes e por cima do tronco.",
		.function_type = FUNC_EXPONENTIAL,
		.initial_a = 0.1f,
		.initial_b = 1.0f,
		.initial_c = 1.3f,
		.target = {
			.x = 13.8f,
			.y = 6.2f,
			.width = 64.0f,
			.height = 64.0f,
			.current_sprite = 0,
			.total_sprites = 7,
			.collision_sprite = NULL
		},
		.obstacles = level_3_obstacles,
		.obstacle_count = ARRAY_COUNT(level_3_obstacles),
		.score_necessary = 2,
		.start_y = 1.4f,
		.backgroud = NULL
	},
	{
		.title = "AQUEDUTO QUEBRADO",
		.objective = "Passe por cima da coluna e por baixo do arco.",
		.function_type = FUNC_LOGARITHMIC,
		.initial_a = 0.5f,
		.initial_b = 4.0f,
		.initial_c = 2.4f,
		.target = {
			.x = 14.3f,
			.y = 6.9f,
			.width = 76.0f,
			.height = 76.0f,
			.current_sprite = 0,
			.total_sprites = 6,
			.collision_sprite = NULL
		},
		.obstacles = level_4_obstacles,
		.obstacle_count = ARRAY_COUNT(level_4_obstacles),
		.score_necessary = 3,
		.start_y = 2.4f,
		.backgroud = NULL
	},
	{
		.title = "COPA DAS ÁRVORES GIGANTES",
		.objective = "Desvie dos troncos e acerte o ninho.",
		.function_type = FUNC_SINUSOIDAL,
		.initial_a = -1.5f,
		.initial_b = 0.5f,
		.initial_c = 5.5f,
		.target = {
			.x = 14.55f,
			.y = 5.70f,
			.width = 64.0f,
			.height = 64.0f,
			.current_sprite = 0,
			.total_sprites = 6,
			.collision_sprite = NULL
		},
		.obstacles = level_5_obstacles,
		.obstacle_count = ARRAY_COUNT(level_5_obstacles),
		.score_necessary = 4,
		.start_y = 5.5f,
		.backgroud = NULL
	},
	{
		.title = "FORTALEZA DO BREJO - ATO I",
		.objective = "Passe por cima da muralha.",
		.function_type = FUNC_NONE,
		.initial_a = 0.0f,
		.initial_b = 1.4f,
		.initial_c = 1.4f,
		.target = {
			.x = 14.0f,
			.y = 5.1f,
			.width = 78.0f,
			.height = 78.0f,
			.current_sprite = 0,
			.total_sprites = 6,
			.collision_sprite = NULL
		},
		.obstacles = level_6_obstacles,
		.obstacle_count = ARRAY_COUNT(level_6_obstacles),
		.score_necessary = 5,
		.start_y = 1.4f,
		.backgroud = NULL
	},
	{
		.title = "SALÕES ALAGADOS - ATO II",
		.objective = "Contorne o totem e passe sob o arco.",
		.function_type = FUNC_NONE,
		.initial_a = 0.0f,
		.initial_b = 1.0f,
		.initial_c = 1.9f,
		.target = {
			.x = 13.85f,
			.y = 4.82f,
			.width = 110.0f,
			.height = 110.0f,
			.current_sprite = 0,
			.total_sprites = 6,
			.collision_sprite = NULL
		},
		.obstacles = level_7_obstacles,
		.obstacle_count = ARRAY_COUNT(level_7_obstacles),
		.score_necessary = 6,
		.start_y = 1.9f,
		.backgroud = NULL
	},
	{
		.title = "CÂMARA DO TRONO - ATO III",
		.objective = "Derrote o chefe final e salve a princesa.",
		.function_type = FUNC_NONE,
		.initial_a = 0.0f,
		.initial_b = 1.0f,
		.initial_c = 1.8f,
		.target = {
			.x = 13.7f,
			.y = 6.3f,
			.width = 110.0f,
			.height = 110.0f,
			.current_sprite = 0,
			.total_sprites = 6,
			.collision_sprite = NULL
		},
		.obstacles = level_8_obstacles,
		.obstacle_count = ARRAY_COUNT(level_8_obstacles),
		.score_necessary = 7,
		.start_y = 1.8f,
		.backgroud = NULL
	}
};

const int levels_count = ARRAY_COUNT(levels);

static bool is_arrow_inside_area(float x, float y, CollisionArea area) {
	return x >= area.x_min && x <= area.x_max &&
		y >= area.y_min && y <= area.y_max;
}

static bool is_arrow_inside_target_area(float x, float y, CollisionTargetArea target) {
	//float screen_w = SCREEN_WIDTH - WORLD_BASE_X - GRAPH_GAP;
	//float screen_h = WORLD_BASE_Y - TOP_PANEL_HEIGHT - GRAPH_GAP;

	float world_w = target.width / PIXELS_PER_UNIT;
	float world_h = target.height / PIXELS_PER_UNIT;

	// Se o sprite for desenhado com topo em scale_to_screen_y(target.y):
	return x >= target.x && x <= (target.x + world_w) &&
		y >= (target.y - world_h) && y <= target.y;
}

ShotResult check_shot_result(const LevelDefinition* level, float x, float y) {

	CollisionArea field = { 0.0f, 0.0f, WORLD_MAX_X, WORLD_MAX_Y };

	if (!is_arrow_inside_area(x, y, field))
		return SHOT_MISSED;

	for (int i = 0; i < level->obstacle_count; i++) {
		if (is_arrow_inside_area(x, y, level->obstacles[i]))
			return SHOT_HIT_OBSTACLE;
	}

	if (is_arrow_inside_target_area(x, y, level->target))
		return SHOT_HIT_TARGET;

	return SHOT_IN_FLIGHT;
}

//ordem disso é a ordem das funções e das fases também
//está fazendo a verificacao pelos game_state na main


LevelExplanation levels_context[] = {
	{
        "Escolha a trajetória",
        "Clique numa função ou use as teclas de 1 a 5. A função escolhida define o desenho da trajetória.",
        "Mude uma letra de cada vez e veja como os pontos amarelos marcam o início do voo. Pressione Espaço para disparar.",
        "",
        "",
        true
    },
    {
        "Linear · y = ax + b",
        "Na função linear, a flecha segue em linha reta. A inclinação é a mesma do início ao fim.",
        "Com A positivo, a flecha sobe. Com A negativo, desce. Com A igual a zero, segue na mesma altura.",
        "B é a altura de saída. Aqui ela fica fixa. Mude A para ajustar a inclinação da flecha.",
        "",
        true
	},
	{
        "Quadrática · y = ax² + bx + c",
        "A função quadrática desenha uma parábola. Ela pode abrir para cima, como um U, ou para baixo, como um arco.",
        "Com A positivo, a curva abre para cima. Com A negativo, abre para baixo. Quando A fica perto de zero, a curva fica mais aberta.",
        "Com B positivo, a flecha sai subindo. Com B negativo, sai descendo. Mudar B também move o topo ou o fundo da curva.",
        "C é a altura inicial, que fica fixa nesta fase. Use A e B para mudar o desenho da curva.",
        true
	},
	{
        "Exponencial · y = a · b^x + c",
        "Na exponencial, a distância até a altura C muda sempre na mesma proporção. A flecha pode se aproximar dessa altura ou se afastar.",
        "A diz a que distância de C a flecha sai. Se A for positivo, sai acima de C. Se for negativo, sai abaixo.",
        "Use B positivo. Se for maior que um, a flecha se afasta da altura C. Abaixo de um, se aproxima. Se for igual a um, segue na mesma altura.",
        "C fica fixo nesta fase. Ajuste A para mudar a altura de saída e B para mudar como a flecha sobe ou desce.",
        true
    },
    {
        "Logarítmica · y = a · ln(bx + 1) + c",
        "Com B positivo, a curva logarítmica começa mais inclinada e vai ficando mais plana conforme a flecha avança.",
        "Com B positivo, a flecha sobe se A for positivo e desce se A for negativo.",
        "Com B positivo, aumentar B deixa a saída mais inclinada. Ao diminuir B, o voo começa mais suave.",
        "C é a altura inicial e fica fixa nesta fase. Use A e B para ajustar a subida ou descida.",
        true
    },
    {
        "Senoidal · y = a · sen(bx) + c",
        "Na senoidal, a flecha sobe e desce em um padrão que se repete. Use esse movimento para desviar dos troncos.",
        "Com A perto de zero, a flecha sobe e desce menos. Trocar o sinal de A inverte a onda.",
        "Com B positivo, aumente B para a flecha subir e descer mais vezes no mesmo trecho. Trocar o sinal de B inverte a onda.",
        "C é a altura de saída e o meio da onda. Ela fica fixa nesta fase.",
        true
	}
};
void draw_explanation(ALLEGRO_FONT* font, LevelExplanation* levels_context) {
	if (!levels_context->status || font == NULL)
		return;

	float box_w = SCREEN_WIDTH * 0.80f;
	float box_h = SCREEN_HEIGHT * 0.80f;
	float box_x1 = (SCREEN_WIDTH - box_w) / 2.0f;
	float box_y1 = (SCREEN_HEIGHT - box_h) / 2.0f;
	float box_x2 = box_x1 + box_w;
	float box_y2 = box_y1 + box_h;

	float padding = 25.0f;
	float text_max_w = box_w - (padding * 2.0f);
	float line_h = (float)al_get_font_line_height(font) + 5.0f;

	al_clear_to_color(al_map_rgb(0, 0, 0));

	ALLEGRO_COLOR back_ground_panel = al_map_rgb(20, 38, 26);
	ALLEGRO_COLOR border = al_map_rgb(235, 195, 55);
	ALLEGRO_COLOR c_title = al_map_rgb(255, 220, 75);
	ALLEGRO_COLOR c_section = al_map_rgb(115, 235, 145);
	ALLEGRO_COLOR c_text = al_map_rgb(255, 255, 255);
	ALLEGRO_COLOR c_hint = al_map_rgb(175, 190, 180);

	al_draw_filled_rounded_rectangle(box_x1, box_y1, box_x2, box_y2, 12.0f, 12.0f, back_ground_panel);
	al_draw_rounded_rectangle(box_x1, box_y1, box_x2, box_y2, 12.0f, 12.0f, border, 3.0f);

	float text_x = box_x1 + padding;
	float cursor_y = box_y1 + padding;

	// multiplico o cursos_y a cada desenho para ficar uma altura fixa para cada item

	//titulo
	if (levels_context->title != NULL) {
		al_draw_text(font, c_title, SCREEN_WIDTH / 2.0f, cursor_y, ALLEGRO_ALIGN_CENTER, levels_context->title);
		cursor_y += line_h * 1.5f;
		al_draw_line(text_x, cursor_y, box_x2 - padding, cursor_y, border, 1.5f);
		cursor_y += line_h * 1.0f;
	}

	// historia da flecha (altura fixa)
	if (levels_context->history != NULL) {
		al_draw_text(font, c_section, text_x, cursor_y, ALLEGRO_ALIGN_LEFT, "Como a função se comporta");
		cursor_y += line_h * 1.2f;

		al_draw_multiline_text(font, c_text, text_x, cursor_y, text_max_w, line_h, ALLEGRO_ALIGN_LEFT, levels_context->history);
		cursor_y += line_h * 2.5f;
	}

	//parametros
	al_draw_text(font, c_section, text_x, cursor_y, ALLEGRO_ALIGN_LEFT, "O que cada letra faz");
	cursor_y += line_h * 1.2f;

	if (levels_context->explanation_a != NULL) {
		al_draw_multiline_text(font, c_text, text_x, cursor_y, text_max_w, line_h, ALLEGRO_ALIGN_LEFT, levels_context->explanation_a);
		cursor_y += line_h * 2.25f;
	}

	if (levels_context->explanation_b != NULL) {
		al_draw_multiline_text(font, c_text, text_x, cursor_y, text_max_w, line_h, ALLEGRO_ALIGN_LEFT, levels_context->explanation_b);
		cursor_y += line_h * 2.25f;
	}

	if (levels_context->explanation_c != NULL) {
		al_draw_multiline_text(font, c_text, text_x, cursor_y, text_max_w, line_h, ALLEGRO_ALIGN_LEFT, levels_context->explanation_c);
	}

	// 4. Rodapé
	al_draw_text(font, c_hint, SCREEN_WIDTH / 2.0f, box_y2 - padding - (line_h * 0.6f), ALLEGRO_ALIGN_CENTER, "Enter ou clique · Começar fase");
}
