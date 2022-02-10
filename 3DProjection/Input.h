#pragma once

#include <Windows.h>

namespace Input
{
	void mainLoop();
	void onFrameEnd();

	bool getKey(char t_key);
	bool getKeyDown(char t_key);
	bool getKeyUp(char t_key);
}