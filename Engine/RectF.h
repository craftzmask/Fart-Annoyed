#pragma once
#include "Vec2.h"

class RectF
{
public:
	RectF() = default;
	RectF(float left, float right, float top, float bottom);
	RectF(const Vec2& topLeft, const Vec2& bottomRight);
	RectF(const Vec2& topLeft, float width, float height);
	bool IsOverlappedWith(const RectF& other) const;
	static RectF FromCenter(const Vec2& pos, float halfWidth, float halfHeight);
	RectF GetExpanded(float padding) const;
public:
	float top;
	float bottom;
	float left;
	float right;
};