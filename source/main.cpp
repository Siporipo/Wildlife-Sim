#include <iostream>
#include <SDL3/SDL.h>

#include "GameMath.hpp"
#include "classes.hpp"

int main() {
	class Game GameHandle;

	Node P1{ .pos = { .x = 0, .y = 0 }, .z = 0 };
	Node P2{ .pos = { .x = 50, .y = 0 }, .z = 0 };
	Node P3{ .pos = { .x = 0, .y = 100 }, .z = 0 };
	Vec2 P4{ .x = 36, .y = 30 };

	Triangle T{ .points = { &P1, &P2, &P3 } };

	Vec3 bary = barycentricCoords(P4, T);
	if (bary.x < 0 || bary.y < 0 || bary.z < 0) {
		std::cout << "No good!\n";
	}

	while (GameHandle.PollEvents()) {
		GameHandle.PresentWindow();
	}

	return 0;
}
