#pragma once

#include <iostream>
#include <array>

#define DO_LOGGING true
#define DO_DRAW_PIXEL_BUFFER true
#define DO_DEBUG_SLEEP true

#define SCREEN_SIZE_X 120
#define SCREEN_SIZE_Y 50

#define FOV 60
#define RENDER_DISTANCE 15
#define MAX_WALL_SIZE 25
#define MIN_WALL_SIZE 5

#define LOG(x) if (DO_LOGGING) std::cout << x << "\n";

namespace Game
{
	void init();
	void mainLoop();
	void tick();
	bool isInBuffer(size_t t_x, size_t t_y);
	void fillPixelBuffer(std::array<std::array<char, SCREEN_SIZE_Y>, SCREEN_SIZE_X>& t_pixelBuffer);
	void printPixelBuffer(const std::array<std::array<char, SCREEN_SIZE_Y>, SCREEN_SIZE_X>& t_pixelBuffer);
}