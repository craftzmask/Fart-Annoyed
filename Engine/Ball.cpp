#include "Ball.h"
#include "SpriteCodex.h"

Ball::Ball(const Vec2& pos, const Vec2& vel)
	:
	pos(pos),
	vel(vel)
{
}

bool Ball::DoWallsCollision(const RectF& walls)
{
	const RectF rect = GetRect();
	
	bool collided = false;
	if (rect.left < walls.left)
	{
		pos.x += walls.left - rect.left;
		RebounceX();
		collided = true;
	}
	else if (rect.right >= walls.right)
	{
		pos.x -= rect.right - walls.right;
		RebounceX();
		collided = true;
	}

	if (rect.top < walls.top)
	{
		pos.y += walls.top - rect.top;
		RebounceY();
		collided = true;
	}
	else if (rect.bottom >= walls.bottom)
	{
		pos.y -= rect.bottom - walls.bottom;
		RebounceY();
		collided = true;
	}

	return collided;
}

void Ball::Draw(Graphics& gfx) const
{
	SpriteCodex::DrawBall(pos, gfx);
}

void Ball::Update(float dt)
{
	pos += vel * dt;
}

void Ball::RebounceX()
{
	vel.x = -vel.x;
}

void Ball::RebounceY()
{
	vel.y = -vel.y;
}

RectF Ball::GetRect() const
{
	return RectF::FromCenter(pos, radius, radius);
}

Vec2 Ball::GetVel() const
{
	return vel;
}

Vec2 Ball::GetPos() const
{
	return pos;
}

void Ball::SetPos(const Vec2& pos)
{
	this->pos = pos;
}

void Ball::SetVel(const Vec2& vel)
{
	this->vel = vel;
}
