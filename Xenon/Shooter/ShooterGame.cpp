#include <memory>
#include "engine/Game.h"

namespace
{
	class ShooterGame : public Game
	{
	public:
		EngineConfig config() const override
		{
			return EngineConfig{ .title = "Xenon Clone", .width = 800, .height = 600 };
		}
	};
}

std::unique_ptr<Game> create_game()
{
	return std::make_unique<ShooterGame>();
}