#include "../include/sprites_maneger.h"
#include "../include/game_config.h"
#include "../include/level_manager.h"
#include <stdio.h> 

void draw_player(PlayerSprite player){
	if (player.robin_ra == NULL)
		return;

	int width_sprite = al_get_bitmap_width(player.robin_ra) / COLUMNS_ROBIN_RA_SPRITE;
	int height_sprite = al_get_bitmap_height(player.robin_ra) / LINES_ROBIN_RA_SPRITE;

	al_draw_scaled_bitmap(
		player.robin_ra,
		player.current_sprite * (width_sprite), player.state * (height_sprite),
		width_sprite, height_sprite,
		player.position_X, player.position_Y,
		player.width, player.height,
		0
	);
}

void draw_target(CollisionTargetArea target) {
	if (target.collision_sprite == NULL)
		return;

	int width_sprite = al_get_bitmap_width(target.collision_sprite) / COLUMNS_ROBIN_RA_SPRITE;
	int height_sprite = al_get_bitmap_height(target.collision_sprite);

	al_draw_scaled_bitmap(
		target.collision_sprite,
		target.current_sprite *(width_sprite), 0,
		width_sprite, height_sprite,
		scale_to_screen_x(target.x), scale_to_screen_y(target.y),
		target.width, target.height,
		0
	);
}

void destroy_player(PlayerSprite* player) {
	if (player->robin_ra != NULL) {
		al_destroy_bitmap(player->robin_ra);
		player->robin_ra = NULL;
	}
}

void destroy_target(CollisionTargetArea* target) {
	if (target->collision_sprite != NULL) {
		al_destroy_bitmap(target->collision_sprite);
		target->collision_sprite = NULL;
	}
}