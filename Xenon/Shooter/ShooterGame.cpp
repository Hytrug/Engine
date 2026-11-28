#include <memory>
#include "engine/Game.h"

namespace
{
	class ShooterGame : public Game
	{
	};
}

std::unique_ptr<Game> create_game()
{
	return std::make_unique<ShooterGame>();
}