#pragma once
#include <cstdint>
#include "structs.hpp"

struct SDL_Window;
struct SDL_Renderer;
union SDL_Event;

class Game {
	public:
		// Init/Deinit
		Game();
		bool Initialize();
		~Game();
		void Quit();

		// Event-based polls
		EventCallback PollFunction();
		bool isRunning();

		// draw calls
		void BeginFrame(const Color24& color);
		void PresentFrame();
		void FillRect(const Vec2& position, const Vec2& size, const Color24& color);
		void FillTriangle(const Vec2* points, const Color24& color);

		// mouse
		Vec2 GetMousePosition();
		Vec2 GetMouseDisplacement();

		// event fptrs
		void (*KeyboardEvent)(const SDL_Event&);
		void (*MouseMovement)(const SDL_Event&);
		void (*MouseClick)(const SDL_Event&);
		void (*MouseWheel)(const SDL_Event&);
		void (*WindowEvent)(const SDL_Event&);
		void (*QuitEvent)(const SDL_Event&);

	private:
		SDL_Window *window = nullptr;
		SDL_Renderer *renderer = nullptr;

		bool is_running = true;
		MousePos mouse_position;
};

