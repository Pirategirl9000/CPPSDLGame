#include "GameController.h"

using namespace gamecont;

SDL_Window* gamecont::window = NULL;

SDL_Surface* gamecont::screen = NULL;

Uint32 gamecont::getPixelValues(SDL_Surface* surface, Uint8 color[3]) {
	return SDL_MapRGB(SDL_GetPixelFormatDetails(screen->format), NULL, color[0], color[1], color[2]);
}

void gamecont::draw() {
	// Clear the screen
	SDL_ClearSurface(screen, 0, 0, 0, 0);

	// Draw the player
	SDL_FillSurfaceRect(screen, playercont::player.rectPtr, getPixelValues(screen, playercont::player.color));
	SDL_UpdateWindowSurface(window);
}

int gamecont::initialize() {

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


void gamecont::start() {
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