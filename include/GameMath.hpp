#pragma once
#include "structs.hpp"

Vec2 subVec2(const Vec2& A, const Vec2& B);
float det2D(float a, float b, float c, float d);
Vec3 barycentricCoords(const Vec2& P, const Triangle& T);
float interpolateBarycentricValues(const Vec3& weights, float v1, float v2, float v3);
