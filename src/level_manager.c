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