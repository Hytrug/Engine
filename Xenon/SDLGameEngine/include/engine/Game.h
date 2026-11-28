//evita que o ficheiro seja incluído mais do que uma vez no mesmo ficheiro de origem
#pragma once

#include <memory>

class Game
{
public:
	virtual ~Game() = default;
};

//Delarada pela engine e definida pelo o jogo.
std::unique_ptr<Game> create_game();