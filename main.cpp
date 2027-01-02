/**
* A CPP program using the Simple DirectMedia Layer Library Version 3 which allows for CPP and C graphics programming. Much of the code is written in a C like manner as my original intent was to write it in C but due to
* limited tutorials on SDL3 in C I decided to stick more with the CPP side of things.
* 
* The aim of this program is primarily to familiarize myself with C and CPP programming as well as C graphics programming
* 
* Author: Violet French
*/

#include "SDL3/SDL.h"  // Manages graphics
#include <stdio.h>     // Basic console IO
#include <chrono>	   // Manages sleep timers for the game loop interval
#include <thread>	   // Allows us to pause the main thread instituting an FPS cap
#include "PlayerController.h"


/**
* The width of the window
*/
const int SCREEN_WIDTH = 1080;

/**
* The height of the window
*/
const int SCREEN_HEIGHT = 720;

/**
* The top of the ground box
*/
const int GROUND_TOP = SCREEN_HEIGHT - 30;

/**
* The frames per second of the program, physics are attached to the FPS. This is the max FPS, the program may dip below this
*/
const int FPS = 60;


/**
* The window for the program
*/
SDL_Window* window = NULL;

/**
* The surface associated with the window, this is what gets drawn to
*/
SDL_Surface* screen = NULL;

/**
* Initializes the SDL scene
* @returns 0 if successful -1 if unsuccessful
*/
int initialize() {

	if (!SDL_Init(SDL_INIT_VIDEO)) {
		printf("Failed to initialize SDL");
		return -1;
	}

	window = SDL_CreateWindow("SDL Game", SCREEN_WIDTH, SCREEN_HEIGHT, NULL);

	if (window == NULL) {
		printf("Failed to create window");
		SDL_Quit();
		return -1;
	}

	screen = SDL_GetWindowSurface(window);

	if (screen == NULL) {
		printf("Failed to get surface from window");
		SDL_DestroyWindow(window);
		SDL_Quit();
		return -1;
	}

	return 0;
}

Uint32 getPixelValues(SDL_Surface* surface, Uint8 color[3]) {
	return SDL_MapRGB(SDL_GetPixelFormatDetails(screen->format), NULL, color[0], color[1], color[2]);
}

/**
* Renders all assets to screen
*/
void draw() {
	// Clear the screen
	SDL_ClearSurface(screen, 0, 0, 0, 0);

	// Draw the player
	SDL_FillSurfaceRect(screen, playercont::player.rectPtr, getPixelValues(screen, playercont::player.color));
	SDL_UpdateWindowSurface(window);
}

/**
* start the game, call once via main thread
*/
void start() {
	SDL_Event event;
	int cont = 1;

	while (cont == 1) {
		std::chrono::time_point nextLoop = std::chrono::steady_clock::now() + std::chrono::milliseconds(1000 / FPS);

		while (SDL_PollEvent(&event)) {
			if (event.type == SDL_EVENT_QUIT) cont = 0;
			else if (event.type == SDL_EVENT_KEY_DOWN || event.type == SDL_EVENT_KEY_UP) playercont::player.handleKey(&event.key);
		}

		playercont::player.move();
		draw();

		std::this_thread::sleep_until(nextLoop);
	}
}

/**
* Driver code for the program
*/
int main(int argc, char* args[]) {
	// Initialize the scene
	if (initialize() < 0) return -1;

	start();



	return 0;
}