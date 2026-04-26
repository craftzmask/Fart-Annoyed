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

bool Brick::TestBallCollision(Ball& ball)
{
	if (!destroyed && rect.GetExpanded(padding).IsOverlappedWith(ball.GetRect()))
	{
		ball.RebounceY();
		destroyed = true;
		return true;
	}

	return false;

}
