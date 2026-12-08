#include "GameMath.hpp"

Vec2 subVec2(const Vec2& A, const Vec2& B) {
	return { B.x - A.x, B.y - A.y };
}

float det2D(float a, float b, float c, float d) {
	return (a*d) - (b*c);
}

Vec3 barycentricCoords(const Vec2& P, const Triangle& T) {
	Vec2 AC = subVec2(T.C->pos,	T.A->pos);
	Vec2 AB = subVec2(T.B->pos,	T.A->pos);
	Vec2 AP = subVec2(P,		T.A->pos);
	Vec2 BC = subVec2(T.C->pos,	T.B->pos);
	Vec2 BP = subVec2(P,		T.B->pos);
	float S_triangle = det2D(AB.x, AC.x, AB.y, AC.y);
	float l_a = det2D(BC.x, BP.x, BC.y, BP.y) / S_triangle;
	float l_b = det2D(AP.x, AC.x, AP.y, AC.y) / S_triangle;
	float l_c = det2D(AB.x, AP.x, AB.y, AP.y) / S_triangle;

	return { l_a, l_b, l_c };
}

float interpolateBarycentricValues(const Vec3& weights, float v1, float v2, float v3) {
	return weights.x * v1 + weights.y * v2 + weights.z * v3;
}
