#pragma once
#include "Graphics.h"
#include "Vec2.h"

class Ball
{
public:
	Ball(const Vec2& pos, const Vec2& vel);
	bool DoWallsCollision(const RectF& walls);
	void Draw(Graphics& gfx);
	void Update(float dt);

private:
	Vec2 pos; // pos center
	Vec2 vel;
	static constexpr float radius = 7.0f;
};