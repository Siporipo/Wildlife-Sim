#include "GameMath.hpp"

Vec2 subVec2(const Vec2& A, const Vec2& B) {
	return { B.x - A.x, B.y - A.y };
}

float det2D(float a, float b, float c, float d) {
	return (a*d) - (b*c);
}

Vec3 barycentricCoords(const Vec2& P, const Triangle& T) {
	Vec2 AC = subVec2(T.points[2]->pos,	T.points[0]->pos);
	Vec2 AB = subVec2(T.points[1]->pos,	T.points[0]->pos);
	Vec2 AP = subVec2(P,			T.points[0]->pos);
	Vec2 BC = subVec2(T.points[2]->pos,	T.points[1]->pos);
	Vec2 BP = subVec2(P,			T.points[1]->pos);
	float S_triangle = det2D(AB.x, AC.x, AB.y, AC.y);
	float l_a = det2D(BC.x, BP.x, BC.y, BP.y) / S_triangle;
	float l_b = det2D(AP.x, AC.x, AP.y, AC.y) / S_triangle;
	float l_c = det2D(AB.x, AP.x, AB.y, AP.y) / S_triangle;

	return { l_a, l_b, l_c };
}
