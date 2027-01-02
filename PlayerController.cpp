#include "PlayerController.h"
using namespace playercont;

// Define the player struct to be shared amongst files
playercont::Player playercont::player;

void playercont::handleKeyEvent(SDL_KeyboardEvent* key) {
	const SDL_Scancode sc = key->scancode;

	if (key->type == SDL_EVENT_KEY_DOWN) {
		if (sc == CONTROLS::LEFT_MOVE) KEYSHELD.LEFT_MOVE = 1;
		if (sc == CONTROLS::RIGHT_MOVE) KEYSHELD.RIGHT_MOVE = 1;
		if (sc == CONTROLS::UP_MOVE) KEYSHELD.UP_MOVE = 1;
		if (sc == CONTROLS::DOWN_MOVE) KEYSHELD.DOWN_MOVE = 1;
	}
	else if (SDL_EVENT_KEY_UP) {
		if (sc == CONTROLS::LEFT_MOVE) KEYSHELD.LEFT_MOVE = 0;
		if (sc == CONTROLS::RIGHT_MOVE) KEYSHELD.RIGHT_MOVE = 0;
		if (sc == CONTROLS::UP_MOVE) KEYSHELD.UP_MOVE = 0;
		if (sc == CONTROLS::DOWN_MOVE) KEYSHELD.DOWN_MOVE = 0;
	}
}

void playercont::movePlayer() {
	float dx = KEYSHELD.RIGHT_MOVE - KEYSHELD.LEFT_MOVE;
	float dy = KEYSHELD.DOWN_MOVE - KEYSHELD.UP_MOVE;

	// Check for zero vector (no change in position)
	if (dx == 0 && dy == 0) return;

	// Normalize
	float mag = sqrt(pow(dx, 2) + pow(dy, 2));
	dx /= mag;
	dy /= mag;

	// Scale the direction vector by the speed of the player
	dx *= player.BASE_SPEED;
	dy *= player.BASE_SPEED;

	// Update players absolute position
	player.position[0] += dx;
	player.position[1] += dy;

	// Update the players rect
	player.rect.x = (int)round(player.position[0]);
	player.rect.y = (int)round(player.position[1]);
}

void playercont::movePlayerTo(float x, float y) {
	player.position[0] = x;
	player.position[1] = y;

	player.rect.x = (int)round(player.position[0]);
	player.rect.y = (int)round(player.position[1]);
}