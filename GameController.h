#pragma once
#ifndef GAME_CONTROLLER_DEF
#define GAME_CONTROLLER_DEF

#include "SDL3/SDL.h"
#include "PlayerController.h"
#include <stdio.h>
#include <chrono>
#include <thread>

/**
* Handles the game context and graphics
*/
namespace gamecont {
	/**
	* The width of the window
	*/
	const int SCREEN_WIDTH = 1080;

	/**
	* The height of the window
	*/
	const int SCREEN_HEIGHT = 720;

	/**
	* The frames per second of the program, physics are attached to the FPS. This is the max FPS, the program may dip below this
	*/
	const int FPS = 60;

	/**
	* The window for the program
	*/
	extern SDL_Window* window;

	/**
	* The surface associated with the window, this is what gets drawn to
	*/
	extern SDL_Surface* screen;

	/**
	* Renders all assets to screen
	*/
	void draw();

	/**
	* Initializes the SDL scene
	* @returns 0 if successful -1 if unsuccessful
	*/
	int initialize();

	/**
	* Gets the pixel values for a surface with the given color (r, g, b)
	* @param *surface The surface to get pixel values for
	* @param color[3] The RGB values to get
	*/
	Uint32 getPixelValues(SDL_Surface* surface, Uint8 color[3]);

	/**
	* start the game, call once via main thread
	*/
	void start();
};

#endif