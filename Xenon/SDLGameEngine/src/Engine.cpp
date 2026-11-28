#include "engine/Engine.h"
#include "Platform.h"

struct Engine::Impl
{
	SdlContext sdl;
	Window window;

	explicit Impl(const EngineConfig& config)
		: window{ config.title, config.width, config.height }
	{
	}
};

Engine::Engine(const EngineConfig& config)
	: impl{ std::make_unique<Impl>(config) }
{
}

Engine::~Engine() = default;

void Engine::run()
{
	bool running = true;
	SDL_Event event;

	while (running)
	{ 
		while (SDL_PollEvent(&event))
		{
			if (event.type == SDL_EVENT_QUIT)
				running = false;
			else if (event.type == SDL_EVENT_KEY_DOWN && event.key.key == SDLK_ESCAPE)
				running = false;
		}
	}
}