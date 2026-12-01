#define SDL_MAIN_HANDLED
#include <SDL3/SDL_main.h>

#include <glad/glad.h>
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
	SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
	SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
	SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 3);
#ifdef __APPLE__
	SDL_GL_SetAttribute(SDL_GL_CONTEXT_FLAGS, SDL_GL_CONTEXT_FORWARD_COMPATIBLE_FLAG);
#endif

	window = SDL_CreateWindow(title.c_str(), width, height, SDL_WINDOW_OPENGL);
	if (window == nullptr)
		throw InitError(std::string("Failed to create window: ") + SDL_GetError());

}

Window::~Window()
{
	SDL_DestroyWindow(window);
}

GLContext::GLContext(const Window& win, bool vsync)
	: window{ win.get() }
{
	context = SDL_GL_CreateContext(window);
	if (context == nullptr)
		throw InitError(std::string("Failed to create OpenGL context: ") + SDL_GetError());

	if (!gladLoadGLLoader(reinterpret_cast<GLADloadproc>(SDL_GL_GetProcAddress)))
	{
		SDL_GL_DestroyContext(context);
		throw InitError("Failed to initialize GLAD");
	}

	if (!GLAD_GL_VERSION_3_3)
	{
		const std::string version = reinterpret_cast<const char*>(glGetString(GL_VERSION));
		const std::string renderer = reinterpret_cast<const char*>(glGetString(GL_RENDERER));
		SDL_GL_DestroyContext(context);
		throw InitError("OpenGL 3.3 is not available. Got: " + version + " (" + renderer + ")");
	}

	SDL_GL_SetSwapInterval(vsync ? 1 : 0);
}

GLContext::~GLContext()
{
	SDL_GL_DestroyContext(context);
}

void GLContext::swapBuffers() const
{
	SDL_GL_SwapWindow(window);
}