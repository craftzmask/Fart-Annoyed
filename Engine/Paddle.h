#pragma once
#include "Graphics.h"
#include "Keyboard.h"
#include "Colors.h"
#include "RectF.h"
#include "Ball.h"

class Paddle
{
public:
	Paddle(const Vec2& pos, const Vec2& vel);
	bool DoWallsCollision(const RectF& walls);
	void Draw(Graphics& gfx) const;
	void Update(const Keyboard& kbd, float dt);
	bool TestBallCollision(Ball& ball);
	RectF GetRect() const;
	Vec2 GetPos() const;

private:
	Vec2 pos; // pos center
	Vec2 vel;
	static constexpr Color color = Colors::White;
	static constexpr Color wingColor = Colors::Red;
	static constexpr float width = 80.0f;
	static constexpr float height = 25.0f;
	static constexpr float wingWidth = 10.0f;
	bool collided = false;
};