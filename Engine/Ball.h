#pragma once
#include "Graphics.h"
#include "Vec2.h"

class Ball
{
public:
	Ball(const Vec2& pos, const Vec2& vel);
	void Draw(Graphics& gfx);

private:
	Vec2 pos; // pos center
	Vec2 vel;
	static constexpr float radius = 7.0f;
};