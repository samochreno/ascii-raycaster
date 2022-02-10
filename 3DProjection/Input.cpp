#include "Input.h"

#include <Windows.h>

namespace Input
{
	bool keyStates[256];
	bool keyStatesLastFrame[256];

	const SHORT keyStateLow = 0;
	const SHORT keyStateHigh = -32767;

	void mainLoop()
	{
		while (true)
		{
			for (int i = 0; i < 256; i++)
			{
				if (GetAsyncKeyState(i) <= keyStateHigh)
					keyStates[i] = true;
			}
		}
	}

	void onFrameEnd()
	{
		for (int i = 0; i < 256; i++)
			keyStatesLastFrame[i] = keyStates[i];

		for (int i = 0; i < 256; i++)
			keyStates[i] = false;
	}

	bool getKey(char t_key)
	{
		return keyStates[t_key];
	}

	bool getKeyDown(char t_key)
	{
		return (!keyStatesLastFrame[t_key]) && keyStates[t_key];
	}

	bool getKeyUp(char t_key)
	{
		return keyStatesLastFrame[t_key] && (!keyStates[t_key]);
	}
}