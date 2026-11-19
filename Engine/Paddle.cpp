#include "Paddle.h"
#include <algorithm>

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

bool Paddle::TestBallCollision(Ball& ball)
{
	const RectF rect = GetRect();
	const RectF ballRect = ball.GetRect();
	const Vec2 ballVel = ball.GetVel();

	if (rect.IsOverlappedWith(ballRect) && ballVel.y > 0)
	{
		if (collided)
		{
			return true;
		}

		// Test side collision
		const Vec2 ballPos = ball.GetPos();
		if (ballPos.x < rect.left || ballPos.x > rect.right)
		{
			ball.RebounceX();
			collided = true;
			return true;
		}

		const float speed = ballVel.GetLength();
		Vec2 dir = ballVel.GetNormalized();
		
		dir.y = -dir.y;

		const float paddleHalfWidth = width / 2.0f;
		const float paddleCenter = rect.left + paddleHalfWidth;
		
		const float offset = ballPos.x - paddleCenter;
		const float ratio = std::clamp(offset / paddleHalfWidth, -1.0f, 1.0f);

		const float bendConstant = 0.75f;

		dir.x += ratio * bendConstant;

		dir = dir.GetNormalized();

		ball.SetVel(dir * speed);

		collided = true;

		return true;
	}
	else
	{
		collided = false;
	}

	return false;
}

RectF Paddle::GetRect() const
{
	return RectF::FromCenter(pos, width / 2, height / 2);
}

Vec2 Paddle::GetPos() const
{
	return pos;
}
