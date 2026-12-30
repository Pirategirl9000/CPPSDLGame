#include "SDL3/SDL.h"  // Manages graphics
#include <stdio.h>     // Basic console IO
#include <chrono>	   // Manages sleep timers for the game loop interval
#include <thread>	   // Allows us to pause the main thread instituting an FPS cap


/**
* The width of the window
*/
const int SCREEN_WIDTH = 640;

/**
* The height of the window
*/
const int SCREEN_HEIGHT = 480;

/**
* The top of the ground box
*/
const int GROUND_TOP = SCREEN_HEIGHT - 30;

/**
* The frames per second of the program, physics are attached to the FPS. This is the max FPS, the program may dip below this
*/
const int FPS = 30;

/**
* The sprint multiplier for the character that augments their speed
*/
const float SPRINT_MULT = 2;

/**
* The base speed of the player before sprint modifiers
*/
const float BASE_SPEED = 1;

/**
* Player is a small square
*/
SDL_Rect player = { SCREEN_WIDTH / 2, GROUND_TOP - 1, 10, 10 };	

/**
* The window for the program
*/
SDL_Window* window = NULL;

/**
* The surface associated with the window, this is what gets drawn to
*/
SDL_Surface* screen = NULL;

/**
* Stores any keys currently held (1=held 0=not)
*/
struct {
	int A;
	int D;
	int SPACE;
	int SPRINT;
} KEYSHELD;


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

Uint32 getPixelValues(SDL_Surface* surface, Uint8 r, Uint8 g, Uint8 b) {
	return SDL_MapRGB(SDL_GetPixelFormatDetails(screen->format), NULL, r, g, b);
}

/**
* Renders all assets to screen
*/
void draw() {
	// Clear the screen
	bool cls = SDL_ClearSurface(screen, 0, 0, 0, 0);

	// Draw the player
	SDL_FillSurfaceRect(screen, &player, getPixelValues(screen, 0xFF, 0x00, 0x00));
	SDL_UpdateWindowSurface(window);
}

/**
* Moves the given object an integer amount
* @param object The SDL Rectangle to be moved
* @param dx The amount in x to move it
* @param dy The amount in y to move it
*/
void move(SDL_Rect* object, int dx, int dy) {
	object->x += dx;
	object->y += dy;
}

/**
* Moves the player one tick forward
*/
void movePlayer() {
	float dx = KEYSHELD.D - KEYSHELD.A;
	if (KEYSHELD.SPRINT == 1) dx *= SPRINT_MULT;

	float dy = 0;


	move(&player, dx, dy);
}

/**
* Handles key press events by updating the KEYSHELD struct
* @param key A pointer to the keyboard event struct
*/
void handleKeyEvent(SDL_KeyboardEvent *key) {
	const SDL_Scancode sc = key->scancode;

	if (key->type == SDL_EVENT_KEY_DOWN) {
		if (sc == SDL_SCANCODE_A) KEYSHELD.A = BASE_SPEED;
		if (sc == SDL_SCANCODE_D) KEYSHELD.D = BASE_SPEED;
		if (sc == SDL_SCANCODE_SPACE) KEYSHELD.SPACE = 1;
		if (sc == SDL_SCANCODE_LSHIFT) KEYSHELD.SPRINT = 1;
	}
	else if (SDL_EVENT_KEY_UP) {
		if (sc == SDL_SCANCODE_A) KEYSHELD.A = 0;
		if (sc == SDL_SCANCODE_D) KEYSHELD.D = 0;
		if (sc == SDL_SCANCODE_SPACE) KEYSHELD.SPACE = 0;
		if (sc == SDL_SCANCODE_LSHIFT) KEYSHELD.SPRINT = 0;
	}
}

/**
* start the game, call once via main thread
*/
void start() {
	using std::chrono::operator""ms;
	SDL_Event event;
	int cont = 1;

	while (cont) {
		std::chrono::time_point nextLoop = std::chrono::steady_clock::now() + std::chrono::milliseconds(1000 / FPS);

		while (SDL_PollEvent(&event)) {
			if (event.type == SDL_EVENT_QUIT) cont = 0;
			else if (event.type == SDL_EVENT_KEY_DOWN || event.type == SDL_EVENT_KEY_UP) handleKeyEvent(&event.key);
		}

		movePlayer();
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