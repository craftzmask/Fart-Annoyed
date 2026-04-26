#pragma once
#include "Graphics.h"
#include "Colors.h"
#include "RectF.h"
#include "Ball.h"

class Brick
{
public:
	Brick() = default;
	Brick(const RectF& rect, Color c);
	void Draw(Graphics& gfx) const;
	bool TestBallCollision(Ball& ball);

private:
	RectF rect;
	Color c;
	static constexpr float padding = 1.0f;
	bool destroyed = false;
};