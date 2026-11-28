#pragma once

#include <stdexcept>
#include <string>
#include <SDL3/SDL.h>

class InitError : public std::runtime_error
{
public:
	explicit InitError(const std::string& message) : std::runtime_error{ message } {}
};

class SdlContext
{
public:
	SdlContext();
	~SdlContext();
	SdlContext(const SdlContext&) = delete;
	SdlContext& operator=(const SdlContext&) = delete;
};

class Window
{
public:
	Window(const std : string & title, int width, int height);
	~Window();
	Window(const Window&) = delete;
	Window& operator=(const Window&) = delete;

	SDL_Widow* get() const { return window; }

private:
	SDL_Window* window{ nullptr };
};