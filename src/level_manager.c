#include "../include/level_manager.h"
#include "../include/game_config.h"
#include  <allegro5/allegro_primitives.h>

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
        {0.0f, 0.0f, 0.0f, 0.0f, 0, NULL},
        level_1_obstacles, ARRAY_COUNT(level_1_obstacles), 0
    },
    {
        "O IMPACTO DA PARÁBOLA", "pensar depois",
        FUNC_QUADRATIC, -1.5f, 6.0f, 0.5f,
        {0.0f, 0.0f, 0.0f, 0.0f, 0, NULL},
        level_2_obstacles, ARRAY_COUNT(level_2_obstacles), 1
    },
    {
        "A ASCENSÃO IMPLACÁVEL", "pensar depois",
        FUNC_EXPONENTIAL, -1.5f, 6.0f, 0.5f,
        {0.0f, 0.0f, 0.0f, 0.0f, 0, NULL},
        level_3_obstacles, ARRAY_COUNT(level_3_obstacles), 2
    },
    {
        "O FREIO DA GRAVIDADE", "pensar depois",
        FUNC_LOGARITHMIC, -1.5f, 6.0f, 0.5f,
        {0.0f, 0.0f, 0.0f, 0.0f, 0, NULL},
        level_4_obstacles, ARRAY_COUNT(level_4_obstacles), 3
    },
    {
        "A DANÇA DAS ONDAS", "pensar depois",
        FUNC_SINUSOIDAL, -1.5f, 6.0f, 0.5f,
        {0.0f, 0.0f, 0.0f, 0.0f, 0, NULL},
        level_5_obstacles, ARRAY_COUNT(level_5_obstacles), 4
    },
    {
        "A EQUAÇÃO DO CAOS", "pensar depois",
        FUNC_NONE, 0.0f, 0.0f, 0.0f,
        {0.0f, 0.0f, 0.0f, 0.0f, 0, NULL},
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

    al_clear_to_color(al_map_rgb(20, 20, 30));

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