#include <exception>
#include <iostream>
#include <memory>
#include "engine/Engine.h"
#include "engine/Game.h"

int main()
{
	try
	{
		std::unique_ptr<Game> game = create_game();
		Engine engine{ game->config() };
		engine.run();
		std::cout << "Engine started successfully!\n";
		return 0;
	}
	catch (const std::exception& error)
	{
		std::cerr << "Fatal error:" << error.what() << '\n';
	}
	return 1;
}