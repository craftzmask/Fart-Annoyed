#pragma once
#include "Graphics.h"
#include "Colors.h"
#include "RectF.h"

class Brick
{
public:
	Brick(const RectF& rect, Color c);
	void Draw(Graphics& gfx);

private:
	RectF rect;
	Color c;
};