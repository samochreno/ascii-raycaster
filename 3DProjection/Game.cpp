#include "Game.h"

#include <chrono>
#include <thread>
#include <array>
#include <iostream>

#include "Player.h"
#include "Input.h"
#include "Physics2D.h"
#include "Ray.h"
#include "SMath.h"
#include "Constants.h"

namespace Game
{
	std::chrono::steady_clock::time_point lastTickTime;
	Player* player;
	double scanLines;

	void init()
	{
		player = new Player();
		lastTickTime = std::chrono::steady_clock::now();
	}

	void mainLoop()
	{
		while (true)
		{
			auto timeBefore = std::chrono::steady_clock::now();

			tick();

			auto timeNow = std::chrono::steady_clock::now();
			auto diff = timeNow - timeBefore;

			// Time delta between frames has to be atleast 1ms.
			if (std::chrono::duration<double, std::milli>(diff).count() < 1)
			{
				using namespace std::chrono_literals;
				std::this_thread::sleep_for(1ms);
			}

			if (DO_DEBUG_SLEEP)
			{
				using namespace std::chrono_literals;
				std::this_thread::sleep_for(10ms);
			}
		}
	}

	void tick()
	{
		auto now = std::chrono::steady_clock::now();
		auto diff = now - lastTickTime;
		auto deltaTime = std::chrono::duration<double, std::milli>(diff / 1000).count();
		lastTickTime = std::chrono::steady_clock::now();

		player->update(deltaTime);

		std::array<std::array<char, SCREEN_SIZE_Y>, SCREEN_SIZE_X> pixelBuffer{};
		for (size_t i = 0; i < pixelBuffer.size(); i++)
			for (size_t j = 0; j < pixelBuffer[i].size(); j++)
				pixelBuffer[i][j] = ' ';

		fillPixelBuffer(pixelBuffer);

		if (DO_DRAW_PIXEL_BUFFER)
			printPixelBuffer(pixelBuffer);

		Input::onFrameEnd();
	}

	bool isInBuffer(size_t t_x, size_t t_y)
	{
		if ((t_x >= 0) && (t_x <= (SCREEN_SIZE_X - 1)))
			if ((t_y >= 0) && (t_y <= (SCREEN_SIZE_Y - 1)))
				return true;

		return false;
	}

	void fillPixelBuffer(std::array<std::array<char, SCREEN_SIZE_Y>, SCREEN_SIZE_X>& t_pixelBuffer)
	{
		auto& pixelBuffer = t_pixelBuffer;

		auto fov = 100;
		auto startRotation = player->rotation - (fov / 2);
		auto currentRotation = startRotation;

		for (int i = 0; i < fov; i++)
		{
			auto ray = Ray(
				player->position,
				SMath::getRotationToDirection(currentRotation)
			);

			auto raycast = Physics2D::rectRaycast(
				ray,
				RENDER_DISTANCE,
				0.5,
				0.5
			);

			if (!raycast.didHit)
			{
				currentRotation++;
				continue;
			}

			auto x = SCREEN_SIZE_X / (double)fov * (currentRotation - startRotation);

			// Fisheye fix.
			auto relativeAbsoluteAngle = abs(currentRotation - player->rotation);
			auto realDistance = cos(relativeAbsoluteAngle) * raycast.distance;

			auto distance = realDistance > RENDER_DISTANCE ? RENDER_DISTANCE : raycast.distance;
			auto brightness = distance / RENDER_DISTANCE * (Const::asciiBrigthness.size() - 1);
			brightness = (brightness > Const::asciiBrigthness.size()) ? (Const::asciiBrigthness.size()) : brightness;
			
			auto wallHeight = ((1 - (distance / RENDER_DISTANCE)) * (MAX_WALL_SIZE - MIN_WALL_SIZE)) + MIN_WALL_SIZE;
			auto startY = (size_t)(((double)SCREEN_SIZE_Y / 2) - (wallHeight / 2));
			for (size_t j = 0; j < wallHeight; j++)
			{
				auto y = startY + j;
				if (isInBuffer(x, y))
					pixelBuffer[x][y] = Const::asciiBrigthness[brightness];
			}

			currentRotation++;
		}
	}

	void printPixelBuffer(const std::array<std::array<char, SCREEN_SIZE_Y>, SCREEN_SIZE_X>& t_pixelBuffer)
	{
		std::cout << std::endl;
		std::string pixelString;

		for (int32_t j = SCREEN_SIZE_Y - 1; j >= 0; j--)
		{
			pixelString += "\n";

			for (size_t i = 0; i < SCREEN_SIZE_X; i++)
				pixelString += t_pixelBuffer[i][j];
		}

		std::cout << pixelString;
	}
}