#include "Brick.h"

Brick::Brick(const RectF& rect, Color c)
	:
	rect(rect),
	c(c)
{
}

void Brick::Draw(Graphics& gfx) const
{
	if (!destroyed)
	{
		gfx.DrawRect(rect.GetExpanded(padding), c);
	}
}

bool Brick::CheckBallCollision(const Ball& ball) const
{
	return !destroyed && rect.GetExpanded(padding).IsOverlappedWith(ball.GetRect());
}

void Brick::ExecuteBallCollision(Ball& ball)
{
	const Vec2 ballPos = ball.GetPos();
	if (ballPos.x <= rect.left || ballPos.x >= rect.right)
	{
		ball.RebounceX();
	}

	ball.RebounceY();
	destroyed = true;
}

Vec2 Brick::GetCenter() const
{
	return Vec2((rect.right - rect.left) / 2.0f, (rect.bottom - rect.top) / 2.0f);
}
