#include "engine/Engine.h"

#include <iostream>
#include <glad/glad.h>
#include "Platform.h"

struct Engine::Impl
{
	SdlContext sdl;
	Window window;
	GLContext gl;

	explicit Impl(const EngineConfig& config)
		: window{ config.title, config.width, config.height }
		, gl{ window, config.vsync }
	{
	}
};

Engine::Engine(const EngineConfig& config)
	: impl{ std::make_unique<Impl>(config) }
{
	std::cout << "GL_VERSION: " << glGetString(GL_VERSION) << '\n'
		<< "GL_RENDERER: " << glGetString(GL_RENDERER) << '\n';

	int pixelWidth = 0, pixelHeight = 0;
	SDL_GetWindowSizeInPixels(impl->window.get(), &pixelWidth, &pixelHeight);
	glViewport(0, 0, pixelWidth, pixelHeight);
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

		glClearColor(0.05f, 0.05f, 0.12f, 1.0f);
		glClear(GL_COLOR_BUFFER_BIT);

		impl->gl.swapBuffers();
	}
}