#pragma once
#include <cstdint>
#include <SDL3/SDL.h>

struct EventCallback {
	void (*fptr)(const SDL_Event&);
	SDL_Event event;
};

struct Vec2 {
	float x, y;
};

struct Vec3 {
	float x, y, z;
};

struct Color24 {
	std::uint8_t r, g, b;
};


struct Node {
	Vec2 pos;
	/* per-layer type where 0 is a layer that doesn't exist
	 * |------|
	 * 00000000
	 */
	std::uint8_t flags;
	std::uint16_t offset;
};

struct Triangle {
	Node *A, *B, *C;
};

struct MousePos {
	Vec2 pos;
	Vec2 delta_pos;
};
