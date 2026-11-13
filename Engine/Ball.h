#pragma once
#include "Graphics.h"
#include "Vec2.h"

class Ball
{
public:
	Ball(const Vec2& pos, const Vec2& vel);
	bool DoWallsCollision(const RectF& walls);
	void Draw(Graphics& gfx) const;
	void Update(float dt);
	void RebounceX();
	void RebounceY();
	RectF GetRect() const;
	Vec2 GetVel() const;
	Vec2 GetPos() const;
	void SetPos(const Vec2& pos);
	void SetVel(const Vec2& vel);
private:
	Vec2 pos; // pos center
	Vec2 vel;
	static constexpr float radius = 7.0f;
};