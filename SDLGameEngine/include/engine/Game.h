//evita que o ficheiro seja incluído mais do que uma vez no mesmo ficheiro de origem
#pragma once

#include <memory>
#include "engine/Engine.h"

class Game
{
public:
	virtual ~Game() = default;

	virtual EngineConfig config() const 
	{
		return {};
	}
};

//Delarada pela engine e definida pelo o jogo.
std::unique_ptr<Game> create_game();