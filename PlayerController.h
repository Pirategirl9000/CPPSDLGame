#pragma once
#ifndef PLAYER_CONTROLLER_DEF
#define PLAYER_CONTROLLER_DEF

#include "SDL3/SDL_rect.h"
#include "SDL3/SDL_events.h"

namespace playercont {
	/**
	* Stores any keys currently held (1=held 0=not)
	*/
	struct {
		int LEFT_MOVE;
		int RIGHT_MOVE;
		int UP_MOVE;
		int DOWN_MOVE;
	} KEYSHELD;


	/**
	* Control scheme for the player
	*/
	enum CONTROLS {
		LEFT_MOVE = SDL_SCANCODE_A,
		RIGHT_MOVE = SDL_SCANCODE_D,
		UP_MOVE = SDL_SCANCODE_W,
		DOWN_MOVE = SDL_SCANCODE_S
	};

	/**
	* Handles key press events by updating the KEYSHELD struct
	* @param key A pointer to the keyboard event struct
	*/
	void handleKeyEvent(SDL_KeyboardEvent* key);

	/**
	* Moves the player one tick forward
	*/
	void movePlayer();

	/**
	* Moves the player to the specified coordinates
	* @param x The x coordinate
	* @param y The y coordinate
	*/
	void movePlayerTo(float x, float y);

	/**
	* The player to control, contains all info needed for manipulating or drawing the player
	*/
	struct Player{
		float BASE_SPEED = 1;																// The speed of the player
		float position[2] = { 0, 0 };														// The absolute position of the player
		SDL_Rect rect = { 0, 0, 10, 10 };													// The SDL_Rect of the player
		const SDL_Rect* rectPtr = &rect;													// A pointer to the player's rectangle used for rendering
		Uint8 color[3] = { 0xFF, 0x00, 0x00 };                                              // The color of the player
		void(*move)() = movePlayer;															// A function for moving the player forward a tick
		void(*moveTo)(float, float) = movePlayerTo;											// Moves the player to the specified coordinates
		void(*handleKey)(SDL_KeyboardEvent*) = handleKeyEvent;								// Handles keydown or keyup events, pass it the key to update the keysheld allowing player control
	};

	/**
	* The player
	*/
	extern Player player;
};

#endif