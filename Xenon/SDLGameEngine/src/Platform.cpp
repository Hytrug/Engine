#define SDL_MAIN_HANDLED
#include <SDL3/SDL_main.h>

#include "Platform.h"

SdlContext::SdlContext()
{
	SDL_SetMainReady();
	if (!SDL_Init(SDL_INIT_VIDEO))
		throw InitError(std::string("SDL initialization error: ") + SDL_GetError());
}

SdlContext::~SdlContext()
{
	SDL_Quit();
}

Window::Window(const std::string& title, int width, int height)
{
	window = SDL_CreateWindow(title.c_str(), width, height, 0);
	if (window == nullptr)
		throw InitError(std::string("Failed to create window: ") + SDL_GetError());

}

Window::~Window()
{
	SDL_DestroyWindow(window);
}