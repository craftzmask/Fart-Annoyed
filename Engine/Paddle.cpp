#include "Paddle.h"

Paddle::Paddle(const Vec2& pos, const Vec2& vel)
	:
	pos(pos),
	vel(vel)
{
}

bool Paddle::DoWallsCollision(const RectF& walls)
{
	const RectF rect = GetRect();
	if (rect.left < walls.left)
	{
		pos.x += walls.left - rect.left;;
		return true;
	}
	else if (rect.right >= walls.right)
	{
		pos.x -= rect.right - walls.right;
		return true;
	}

	return false;
}

void Paddle::Draw(Graphics& gfx) const
{
	const RectF rect = GetRect();
	gfx.DrawRect(rect, wingColor);
	gfx.DrawRect(RectF(rect.left + wingWidth, rect.right - wingWidth, rect.top, rect.bottom), color);
}

void Paddle::Update(const Keyboard& kbd, float dt)
{
	if (kbd.KeyIsPressed(VK_LEFT))
	{
		pos.x -= vel.x * dt;
	}
	if (kbd.KeyIsPressed(VK_RIGHT))
	{
		pos.x += vel.x * dt;
	}
}

bool Paddle::TestBallCollision(Ball& ball) const
{
	const RectF rect = GetRect();
	if (rect.IsOverlappedWith(ball.GetRect()) && ball.GetVel().y > 0)
	{
		ball.RebounceY();
		return true;
	}

	return false;

}

RectF Paddle::GetRect() const
{
	return RectF::FromCenter(pos, width / 2, height / 2);
}
