#include <iostream>
#include <thread>

#include "Map.h"
#include "Input.h"
#include "Game.h"

int main()
{	
	Map::init();
	Game::init();

	std::thread inputThread(Input::mainLoop);
	std::thread gameThread(Game::mainLoop);

	inputThread.join();
	gameThread.join();
}