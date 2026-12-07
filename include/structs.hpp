#pragma once

typedef struct Vec2 {
	float x, y;
} Vec2;

typedef struct Vec3 {
	float x, y, z;
} Vec3;


typedef struct Node {
	Vec2 pos;
	float z;
} Node;

typedef struct Triangle {
	Node* points[3];
} Triangle;

