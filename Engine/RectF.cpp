#include "RectF.h"

RectF::RectF(float left, float right, float top, float bottom)
	:
	left(left),
	right(right),
	top(top),
	bottom(bottom)
{}

RectF::RectF(const Vec2& topLeft, const Vec2& bottomRight)
	:
	RectF(topLeft.x, bottomRight.x, topLeft.y, bottomRight.y)
{
}

RectF::RectF(const Vec2& topLeft, float width, float height)
	:
	RectF(topLeft, Vec2(topLeft.x + width, topLeft.y + height))
{
}

bool RectF::IsOverlappedWith(const RectF& other) const
{
	return 
		left <= other.right &&
		right >= other.left &&
		top <= other.bottom &&
		bottom >= other.top;
}

RectF RectF::FromCenter(const Vec2& pos, float halfWidth, float halfHeight)
{
	const Vec2 topLeft(pos.x - halfWidth, pos.y - halfHeight);
	const Vec2 bottomRight(pos.x + halfWidth, pos.y + halfHeight);
	return RectF(topLeft, bottomRight);
}

RectF RectF::GetExpanded(float padding) const
{
	return RectF(left + padding, right - padding, top + padding, bottom - padding);
}
