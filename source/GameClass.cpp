#include <SDL3/SDL.h>
#include <cstdint>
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
	SDL_Event e;
	while (SDL_PollEvent(&e)) {}
	SDL_Quit();
	is_running = false;
}

bool Game::Initialize() {
	is_running = true;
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

void Game::BeginFrame(const Color24& color) {
	SDL_SetRenderDrawColor(renderer, color.r, color.g, color.b, 255);
	SDL_RenderClear(renderer);
}

void Game::PresentFrame() {
	SDL_RenderPresent(renderer);
}

void Game::FillRect(const Vec2& position, const Vec2& size, const Color24& color) {
	SDL_SetRenderDrawColor(renderer, color.r, color.g, color.b, 255);
	SDL_FRect r = { position.x, position.y, size.x, size.y };
	SDL_RenderFillRect(renderer, &r);
}

void Game::FillTriangle(const Vec2* points, const Color24& color) {
	SDL_Vertex vertices[3];
	//vertices[0] = { {points[0].x, points[0].y}, {255.0f/color.r, 255.0f/color.g, 255.0f/color.b}, {0,0} };
	//vertices[1] = { {points[1].x, points[1].y}, {255.0f/color.r, 255.0f/color.g, 255.0f/color.b}, {0,0} };
	//vertices[2] = { {points[2].x, points[2].y}, {255.0f/color.r, 255.0f/color.g, 255.0f/color.b}, {0,0} };
	vertices[0] = { {points[0].x, points[0].y}, {1.0f, 0, 0}, {0,0} };
	vertices[1] = { {points[1].x, points[1].y}, {0, 1.0f, 0}, {0,0} };
	vertices[2] = { {points[2].x, points[2].y}, {0, 0, 1.0f}, {0,0} };
	SDL_RenderGeometry(renderer, nullptr, vertices, 3, nullptr, 0);
}

EventCallback Game::PollFunction() {
	SDL_Event event;
	EventCallback ecb;
	ecb.fptr = nullptr;
	if (SDL_PollEvent(&event)) {
		ecb.event = event;
		switch (event.type) {
			case SDL_EVENT_QUIT:
				ecb.fptr = QuitEvent;
				break;
			case SDL_EVENT_KEY_UP:
			case SDL_EVENT_KEY_DOWN:
				ecb.fptr = KeyboardEvent;
				break;
			case SDL_EVENT_MOUSE_MOTION:
				mouse_position.pos = { event.motion.x, event.motion.y };
				mouse_position.delta_pos = { event.motion.xrel, event.motion.yrel };
				ecb.fptr = MouseMovement;
				break;
			case SDL_EVENT_MOUSE_BUTTON_UP:
			case SDL_EVENT_MOUSE_BUTTON_DOWN:
				ecb.fptr = MouseClick;
				break;
			case SDL_EVENT_MOUSE_WHEEL:
				ecb.fptr = MouseWheel;
				break;
			case SDL_EVENT_WINDOW_RESIZED:
			case SDL_EVENT_WINDOW_MOVED:
				ecb.fptr = WindowEvent;
				break;
			default:
				break;
		}
	}
	return ecb;
}

bool Game::isRunning() {
	return is_running;
}

Vec2 Game::GetMousePosition() {
	return mouse_position.pos;
}

Vec2 Game::GetMouseDisplacement() {
	return mouse_position.delta_pos;
}
