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
	{ .x_min = 4.1f, .y_min = 0.0f, .x_max = 5.0f, .y_max = 6.9f },
	{ .x_min = 7.5f, .y_min = 4.8f, .x_max = 9.2f, .y_max = 9.0f },
	{ .x_min = 7.8f, .y_min = 3.6f, .x_max = 8.7f, .y_max = 4.8f },
	{ .x_min = 11.3f, .y_min = 0.0f, .x_max = 12.2f, .y_max = 6.8f },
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
	{ .x_min = 3.2f, .y_min = 0.0f, .x_max = 5.0f, .y_max = 5.2f },
	{ .x_min = 6.2f, .y_min = 7.4f, .x_max = 9.7f, .y_max = 9.0f },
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
        "Quando o campo vira um verdadeiro teste de improviso contra os planos dos vilões, cabe a você escolher a flecha certa e moldar a trajetória do zero para vencer o caos.",
        "a, b e c (Seu Arsenal Completo): Aqui você escolhe qual função (1 a 5) vai usar e combina a, b e c livremente — cada letra assume o papel da função escolhida naquela hora para abrir caminho até o alvo.",
        "",
        "",
        true
	},
	{
        "Linear — O DISPARO CERTEIRO (y = ax + b)",
        "Forjada pelos arqueiros do pântano para cortes limpos e sem rodeios, a Flecha Reta corta o ar numa linha firme e previsível. É o tiro clássico do Robin Rã quando o caminho está livre e o alvo pede precisão direta.",
        "A : (Inclinação / Mira): É o ângulo da sua mira! Valores positivos fazem a flecha subir pelo campo, valores negativos fazem mergulhar e 0 deixa o voo reto na horizontal. Quanto maior o valor, mais íngreme fica a subida ou descida.",
        "B : (Altura de Largada): É o ponto onde a flecha já sai do arco (quando x = 0). Subir ou descer b move toda a linha para cima ou para baixo sem mudar o ângulo dela.",
        "",
        true
	},
	{
        "Quadrática — O Impacto da Parábola (y = ax² + bx + c)",
        "Encantada com o peso da gravidade, a Flecha do Arco ganha impulso na saída e descreve uma curva elegante pelo céu antes de descer sobre o alvo — perfeita para passar por cima de barreiras altas e cair lá do alto.",
        "A : (Força da Curva / Gravidade): Define o formato do arco! Se a for negativo, faz aquele arco clássico de queda (∩) puxando a flecha para baixo; se for positivo, faz um vale (∪). Quanto maior o módulo de a, mais fechada e acentuada fica a curva.",
        "B : (Impulso Inicial): É o empurrão de saída do arco! Ajusta a inclinação logo no começo do voo e desloca o pico/vale da curva para a esquerda ou direita.",
        "C : (Altura Inicial): É de que altura a flecha parte quando x = 0 — como subir ou descer o ponto onde você estica o arco.",
        true
	},
	{
        "Exponencial — A Ascensão Implacável (y = a * (b^x) + c)",
        "Dizem as lendas do brejo que esta flecha guarda uma faísca indomável: no começo parece contida, mas se o encantamento pegar embalo, ganha velocidade e altura num ritmo explosivo que pega qualquer vilão desprevenido.",
        "A : (Potência e Sentido): Multiplica o efeito da flecha e define o lado da explosão — positiva empurra para cima, negativa faz mergulhar, e o tamanho de a deixa a curva mais forte ou mais contida.",
        "B : (Ritmo / Embate): É o motor da aceleração (sempre maior que 0). Se b for maior que 1 (como 2), ela começa mais suave e dispara com tudo lá na frente; se ficar entre 0 e 1, cai rápido e vai se acomodando.",
        "C : (Chão / Patamar Base): Desloca toda a trajetória verticalmente. Repare que no início (x = 0), a flecha sai da altura a + c (já que b^0 = 1).",
        true
	},
	{
        "Logarítmica — O Freio da Gravidade (y = a * ln(bx + 1) + c)",
        "Criada por inventores astutos, a Flecha do Gancho dá um salto rápido logo ao deixar a corda e depois planifica o voo, deslizando suave pela distância como quem encontra uma corrente de ar favorável.",
        "A : (Altura do Gancho): Controla o quanto a flecha sobe antes de começar a estabilizar quase na horizontal — maior a significa um gancho mais alto.",
        "B : (Arranque Inicial): Controla o quão rápido ela ganha altura logo nos primeiros metros após sair do arco.",
        "C : (Ponto de Partida): É a altura exata em y onde a flecha começa quando x = 0 (graças ao + 1 dentro do logaritmo, ela sempre parte de c sem engasgar no zero).",
        true
	},
	{
        "Senoidal — O Impacto da Parábola (y = ax² + bx + c)",
        "Impregnada com o ritmo das águas e do vento, a Flecha das Marés não segue numa direção só: ela serpenteia pelo ar em ondas contínuas, subindo e descendo para driblar obstáculos no caminho.",
        "A : (Amplitude / Tamanho da Onda): É a distância máxima que a flecha sobe ou desce em relação ao meio da onda (ela oscila entre c - a e c + a).",
        "B : (Frequência / Repetição): Define quantas ondas a flecha faz no trajeto! Quanto maior o b, mais vezes ela sobe e desce antes de chegar ao fim.",
        "C :(Eixo Central / Altura Média): É a linha do meio em torno da qual a onda balança — e também a altura exata de onde a flecha sai em x = 0.",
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