#pragma once

struct SDL_Window;
struct SDL_Renderer;

class Game {
	public:
		Game();
		~Game();
		bool Initialize();
		bool PollEvents();
		void PresentWindow();
		void Quit();

	private:
		SDL_Window *window = nullptr;
		SDL_Renderer *renderer = nullptr;
};

