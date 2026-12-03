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
		.objective = "Acerte o alvo passando entre a pedra e o galho",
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
		.objective = "Contorne o monolito com uma parabola",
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
		.objective = "Passe sob as raizes e suba sobre o tronco",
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
		.objective = "Suba rapido sobre a coluna e passe sob o arco",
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
		.title = "COPA DAS ARVORES GIGANTES",
		.objective = "Desvie dos troncos em onda ate o ninho",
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
		.objective = "Supere a muralha sem usar tiro reto!",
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
		.title = "SALOES ALAGADOS - ATO II",
		.objective = "Supere o totem e o arco sem usar tiro reto!",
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
		.title = "CAMARA DO TRONO - ATO III",
		.objective = "Derrote o Boss final e salve a Princesa!",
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
        "Caos — A Equação do Caos (Livre)",
        "Quando o campo vira um verdadeiro teste de improviso contra os planos dos vilões, cabe a você escolher a flecha certa e moldar sua trajetória para vencer o caos.",
        "a, b e c (Seu Arsenal Completo): Aqui você pode escolher qualquer uma das cinco funções e combinar seus parâmetros livremente. Cada letra terá uma função diferente dependendo da flecha escolhida.",
        "",
        "",
        true
    },
    {
        "Linear — O Disparo Certeiro (y = ax + b)",
        "Forjada pelos arqueiros do pântano, a Flecha Reta corta o ar em uma linha firme e previsível. É a escolha ideal para quem busca precisão e quer atingir seus alvos com um disparo direto.",
        "A (Inclinação): Define o quanto a reta sobe ou desce. Se A for positivo, a reta sobe da esquerda para a direita. Se for negativo, ela desce. Quanto maior o valor de A, mais inclinada fica a reta.",
        "B (Altura Inicial): Aumentar B faz com que a reta suba no eixo Y, enquanto diminuir B faz ela descer.",
        "",
        true
	},
	{
        "Quadrática — O Impacto da Parábola (y = ax² + bx + c)",
        "Encantada pelas forças da natureza, a Flecha da Parábola descreve uma curva pelo céu, subindo e descendo durante seu percurso. Seu formato permite passar por cima de obstáculos e alcançar alvos em diferentes alturas.",
        "A (Curvatura): Define para qual direção a parábola está virada. Se A for positivo, ela fica em formato de U. Se for negativo, fica em formato de arco invertido. Quanto maior o valor de A, mais fechada fica a curva.",
        "B (Inclinação): Influencia a inclinação da curva e a posição do seu ponto mais alto ou mais baixo. Alterar B faz esse ponto se deslocar para a esquerda ou para a direita.",
        "C (Altura Inicial):  Define o ponto onde a parábola cruza o eixo Y. Aumentar C faz esse ponto ficar mais alto, enquanto diminuir C faz ele ficar mais baixo.",
        true
	},
	{
        "Exponencial — A Ascensão Implacável (y = a * (b^x) + c)",
        "Dizem as lendas do brejo que esta flecha guarda uma energia misteriosa. Seu movimento pode começar devagar e ganhar intensidade rapidamente, surpreendendo qualquer vilão que estiver pelo caminho.",
        "A (Multiplicador): Multiplica os valores da função. Quanto maior A, maior a variação da altura da flecha. Se A for negativo, a curva fica invertida.",
        "B (Crescimento): Define como a flecha muda de altura. Se B for maior que 1, a flecha sobe cada vez mais rápido. Se B estiver entre 0 e 1, ela desce gradualmente em direção ao solo.",
        "C (Altura de Referência): Define a altura (eixo Y) de onde a curva se aproxima. Quanto maior C, mais alto será esse ponto.",
        true
    },
    {
        "Logarítmica — O Gancho do Pântano (y = a * ln(bx + 1) + c)",
        "Criada pelos inventores mais astutos do pântano, a Flecha do Gancho sobe rapidamente no início do percurso, mas vai perdendo intensidade conforme avança. Uma trajetória diferente para surpreender os inimigos!",
        "A (Altura da Flecha): Controla o quanto a flecha sobe ou desce durante o voo. Quanto maior A, maior a subida. Com A negativo, a flecha desce.",
        "B (Velocidade da Curva): Controla o quanto a flecha sobe logo no começo do voo. Quanto maior B, mais rápido ela sobe no início.",
        "C (Altura de Início): Define em qual altura a flecha começa no gráfico. Quanto maior C, mais alto ela começa. Quanto menor C, mais baixo ela começa.",
        true
    },
    {
        "Senoidal — A Dança das Marés (y = a * sen(bx) + c)",
        "Impregnada com a magia das águas e dos ventos, a Flecha das Marés percorre o campo em movimentos ondulatórios. Sua trajetória sobe e desce continuamente, criando ondas capazes de contornar obstáculos e confundir os adversários.",
        "A (Amplitude): Define a altura das ondas. Quanto maior A, mais alto e mais baixo a flecha vai chegar. Se A for negativo, a onda começa descendo em vez de subir.",
        "B (Frequência): Define quantas vezes a flecha sobe e desce. Quanto maior B em módulo, mais ondas aparecem ao longo do percurso.",
        "C (Altura Média): Define o ponto de início no eixo Y. Aumentar C faz as ondas ficarem mais altas no gráfico, enquanto diminuir C faz elas ficarem mais baixas.",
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
		al_draw_text(font, c_section, text_x, cursor_y, ALLEGRO_ALIGN_LEFT, "A LENDA DA FLECHA:");
		cursor_y += line_h * 1.2f;

		al_draw_multiline_text(font, c_text, text_x, cursor_y, text_max_w, line_h, ALLEGRO_ALIGN_LEFT, levels_context->history);
		cursor_y += line_h * 4.5f;
	}

	//parametros
	al_draw_text(font, c_section, text_x, cursor_y, ALLEGRO_ALIGN_LEFT, "COMO OS PARAMETROS FUNCIONAM:");
	cursor_y += line_h * 1.2f;

	if (levels_context->explanation_a != NULL) {
		al_draw_multiline_text(font, c_text, text_x, cursor_y, text_max_w, line_h, ALLEGRO_ALIGN_LEFT, levels_context->explanation_a);
		cursor_y += line_h * 4.0f;
	}

	if (levels_context->explanation_b != NULL) {
		al_draw_multiline_text(font, c_text, text_x, cursor_y, text_max_w, line_h, ALLEGRO_ALIGN_LEFT, levels_context->explanation_b);
		cursor_y += line_h * 4.0f;
	}

	if (levels_context->explanation_c != NULL) {
		al_draw_multiline_text(font, c_text, text_x, cursor_y, text_max_w, line_h, ALLEGRO_ALIGN_LEFT, levels_context->explanation_c);
	}

	// 4. Rodapé
	al_draw_text(font, c_hint, SCREEN_WIDTH / 2.0f, box_y2 - padding - (line_h * 0.6f), ALLEGRO_ALIGN_CENTER, "[ENTER] ou Clique para iniciar o disparo");
}