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
	if (destroyed)
	{
		return false;
	}

	const RectF ballRect = ball.GetRect();
	if (
		rect.left <= ballRect.right &&
		rect.right >= ballRect.left &&
		rect.top <= ballRect.bottom && 
		rect.bottom >= ballRect.top
	) {
		ball.RebounceY();
		destroyed = true;
	}

	return destroyed;

}
