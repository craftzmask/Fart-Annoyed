/****************************************************************************************** 
 *	Chili DirectX Framework Version 16.07.20											  *	
 *	Game.cpp																			  *
 *	Copyright 2016 PlanetChili.net <http://www.planetchili.net>							  *
 *																						  *
 *	This file is part of The Chili DirectX Framework.									  *
 *																						  *
 *	The Chili DirectX Framework is free software: you can redistribute it and/or modify	  *
 *	it under the terms of the GNU General Public License as published by				  *
 *	the Free Software Foundation, either version 3 of the License, or					  *
 *	(at your option) any later version.													  *
 *																						  *
 *	The Chili DirectX Framework is distributed in the hope that it will be useful,		  *
 *	but WITHOUT ANY WARRANTY; without even the implied warranty of						  *
 *	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the						  *
 *	GNU General Public License for more details.										  *
 *																						  *
 *	You should have received a copy of the GNU General Public License					  *
 *	along with The Chili DirectX Framework.  If not, see <http://www.gnu.org/licenses/>.  *
 ******************************************************************************************/
#include "MainWindow.h"
#include "Game.h"
#include "SpriteCodex.h"

Game::Game( MainWindow& wnd )
	:
	wnd( wnd ),
	gfx( wnd ),
	ball(Vec2(400.0f, 510.0f), Vec2(0.0f, 0.0f)),
	walls(0.0f, float(Graphics::ScreenWidth), 0.0f, float(Graphics::ScreenHeight)),
	pad(Vec2(400.0f, 530.0f), Vec2(300.0f, 0.0f)),
	brickSound(L"Sounds\\arkbrick.wav"),
	padSound(L"Sounds\\arkpad.wav")
{
	const Vec2 topLeft(40.0f, 40.0f);
	const float brickWidth = 60.0f;
	const float brickHeight = 30.0f;

	const Color brickColors[4] = {
		Colors::Blue,
		Colors::Green,
		Colors::Red,
		Colors::Yellow
	};

	for (int y = 0; y < nBrickRow; y++)
	{
		for (int x = 0; x < nBrickColumn; x++)
		{
			const Vec2 pos(topLeft + Vec2(x * brickWidth, y * brickHeight));
			bricks[x + nBrickColumn * y] = Brick(RectF(pos, brickWidth, brickHeight), brickColors[y]);
		}
	}
}

void Game::Go()
{
	gfx.BeginFrame();

	float elapsedTime = ft.Mark();
	while (elapsedTime > 0.0f)
	{
		const float dt = std::min(0.0025f, elapsedTime);
		UpdateModel(dt);
		elapsedTime -= dt;
	}

	ComposeFrame();
	gfx.EndFrame();
}

void Game::UpdateModel(float dt)
{
	if (!isGameOver)
	{
		pad.Update(wnd.kbd, dt);
		pad.DoWallsCollision(walls);
		if (pad.TestBallCollision(ball))
		{
			padSound.StopAll();
			padSound.Play();
		}

		ball.Update(dt);
		ball.DoWallsCollision(walls);

		// Prevent both bricks being destroyed at once
		bool collisionHappened = false;
		int brickToBeDestroyedIndex = -1;
		float oldCollisionDist = -1.0f;

		for (int i = 0; i < nBricks; i++)
		{
			if (bricks[i].CheckBallCollision(ball))
			{
				const float newCollisionDist = (ball.GetPos() - bricks[i].GetCenter()).GetLengthSq();
				if (collisionHappened)
				{
					// If collision happened before, then we will destroy the closest brick to the ball
					if (newCollisionDist < oldCollisionDist)
					{
						brickToBeDestroyedIndex = i;
						oldCollisionDist = newCollisionDist;
					}
				}
				else
				{
					collisionHappened = true;
					brickToBeDestroyedIndex = i;
					oldCollisionDist = newCollisionDist;
				}
			}
		}

		if (collisionHappened)
		{
			bricks[brickToBeDestroyedIndex].ExecuteBallCollision(ball);
			brickSound.Play();
		}

		if (ball.GetRect().bottom == gfx.ScreenHeight)
		{
			isGameOver = true;
		}

		if (!isGameStarted)
		{
			if (wnd.kbd.KeyIsPressed(VK_SPACE))
			{
				// Init ball velocity once
				ball.SetVel(Vec2(100.0f, -300.0f));
				isGameStarted = true;
			}

			// When the game has not started, move the ball along with paddle
			ball.SetPos({ pad.GetPos().x, ball.GetPos().y });
		}
	}
}

void Game::ComposeFrame()
{
	for (const Brick& brick : bricks)
	{
		brick.Draw(gfx);
	}

	ball.Draw(gfx);
	pad.Draw(gfx);

	if (isGameOver)
	{
		SpriteCodex::DrawGameOver(358, 268, gfx);
	}
}
