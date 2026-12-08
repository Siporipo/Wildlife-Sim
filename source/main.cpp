#include <iostream>
#include <SDL3/SDL.h>
#include <array>

#include "GameMath.hpp"
#include "classes.hpp"
#include "globals.hpp"

void KeyboardEvent(const SDL_Event& e) {
	//std::cout << "KeyboardEvent\n";
	return;
}
void MouseMovement(const SDL_Event& e) {
	//std::cout << "MouseMovement\n";
	return;
}
void MouseClick(const SDL_Event& e) {
	//std::cout << "MouseClick\n";
	return;
}
void MouseWheel(const SDL_Event& e) {
	//std::cout << "MouseWheel\n";
	return;
}
void WindowEvent(const SDL_Event& e) {
	//std::cout << "WindowEvent\n";
	return;
}
void QuitEvent(const SDL_Event& e) {
	//std::cout << "QuitEvent\n";
	GameHandle.Quit();
}

int main() {
	GameHandle.KeyboardEvent = KeyboardEvent;
	GameHandle.MouseMovement = MouseMovement;
	GameHandle.MouseClick = MouseClick;
	GameHandle.MouseWheel = MouseWheel;
	GameHandle.WindowEvent = WindowEvent;
	GameHandle.QuitEvent = QuitEvent;

	while (GameHandle.isRunning()) {
		EventCallback ecb = GameHandle.PollFunction();
		while (ecb.fptr != nullptr) {
			(*(ecb.fptr))(ecb.event);
			ecb = GameHandle.PollFunction();
		}
		GameHandle.BeginFrame({ 50, 50, 50 });
		
		// triangle
		std::array<Vec2, 3> vertices;
		vertices[0] = { 200, 40 };
		vertices[1] = { 100, 190 };
		vertices[2] = { 300, 190 };
		GameHandle.FillTriangle(&vertices[0], {255, 255, 255});

		std::array<float, 3> height_values{0, 10, -10};

		Node nodes[3];
		nodes[0] = { { 200, 40 }, 0, 0 };
		nodes[1] = { { 100, 190 }, 0, 1 };
		nodes[2] = { { 300, 190 }, 0, 2 };
		Triangle T = { &nodes[0], &nodes[1], &nodes[2] };
		Vec3 bary = barycentricCoords(GameHandle.GetMousePosition(), T);
		if (bary.x < 0 || bary.y < 0 || bary.z < 0) {
			GameHandle.FillRect(
				subVec2({5, 5}, GameHandle.GetMousePosition()),
				{10, 10},
				{ 255, 0, 0 }
			);
		} else {
			GameHandle.FillRect(
				subVec2({5, 5}, GameHandle.GetMousePosition()),
				{10, 10},
				{ 255, 255, 255 }
			);
			std::cout << interpolateBarycentricValues(bary, height_values[0], height_values[1], height_values[2]) << "\n";
		}


		GameHandle.PresentFrame();
	}
	GameHandle.Quit();

	return 0;
}
