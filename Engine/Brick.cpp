#include "Brick.h"

Brick::Brick(const RectF& rect, Color c)
	:
	rect(rect),
	c(c)
{
}

void Brick::Draw(Graphics& gfx)
{
	if (!destroyed)
	{
		gfx.DrawRect(rect, c);
	}
}

bool Brick::TestBallCollision(Ball& ball)
{
	if (!destroyed && rect.IsOverlappedWith(ball.GetRect()))
	{
		ball.RebounceY();
		destroyed = true;
		return true;
	}

	return false;

}
