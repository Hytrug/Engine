#include <iostream>
#include <memory>
#include "engine/Game.h"

int main()
{
	std::unique_ptr<Game> game = create_game();
	std::cout << "Engine started successfully!\n";
	return 0;
}