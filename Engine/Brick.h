#pragma once
#include "Graphics.h"
#include "Colors.h"
#include "RectF.h"
#include "Ball.h"
#include "Vec2.h"

class Brick
{
public:
	Brick() = default;
	Brick(const RectF& rect, Color c);
	void Draw(Graphics& gfx) const;
	bool CheckBallCollision(const Ball& ball) const;
	void ExecuteBallCollision(Ball& ball);
	Vec2 GetCenter() const;

private:
	RectF rect;
	Color c;
	static constexpr float padding = 1.0f;
	bool destroyed = false;
};