#include <SDL3/SDL.h>
#include "classes.hpp"

Game::Game() {
	Initialize();
}
Game::~Game() {
	Quit();
}

void Game::Quit() {
	SDL_DestroyWindow(window);
	SDL_DestroyRenderer(renderer);
	PollEvents();
	SDL_Quit();
}

bool Game::Initialize() {
	if (!SDL_Init(SDL_INIT_VIDEO)) {
		goto FAIL_INIT;
	}
	window = SDL_CreateWindow("Warriors", 960, 720, SDL_WINDOW_RESIZABLE);
	if (window == nullptr) {
		goto FAIL_INIT;
	}
	renderer = SDL_CreateRenderer(window, nullptr);
	if (renderer == nullptr) {
		goto FAIL_INIT;
	}

	return true;
FAIL_INIT:
	Quit();
	return false;
}

void Game::PresentWindow() {
	SDL_SetRenderDrawColor(renderer, 100, 80, 200, 0);
	SDL_RenderClear(renderer);

	// draw calls go here

	SDL_RenderPresent(renderer);
}

bool Game::PollEvents() {
	SDL_Event event;
	while (SDL_PollEvent(&event)) {
		switch (event.type) {
			case SDL_EVENT_QUIT:
				Quit();
				return false;
			default:
				break;
		}
	}
	return true;
}
