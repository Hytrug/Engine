#include "engine/Engine.h"

#include <cmath>
#include <iostream>
#include <glad/glad.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include "Mesh.h"
#include "Platform.h"
#include "Shader.h"
#include "SpriteSheet.h"
#include "Texture.h"

namespace
{
	constexpr const char* kVertexShader = R"glsl(
	#version 330 core 
	layout (location = 0) in vec2 position;
	layout (location = 1) in vec2 texCoord;
	uniform mat4 projection;
	uniform mat4 model;
	uniform vec4 uvRect;
	out vec2 TexCoord;
	void main()
	{
		TexCoord = uvRect.xy + texCoord * uvRect.zw;
		gl_Position = projection * model * vec4(position, 0.0, 1.0);
	}
	)glsl";

	constexpr const char* kFragmentShader = R"glsl(
	#version 330 core
	in vec2 TexCoord;
	out vec4 outColor;
	uniform sampler2D tex;
	void main()
	{
		outColor = texture(tex, TexCoord);
	}
	)glsl";

	constexpr const char* kTestTexture = "Ship1.bmp";
	constexpr int kTestColumns = 7;
	constexpr int kTestRows = 1;
}

struct Engine::Impl
{
	SdlContext sdl;
	Window window;
	GLContext gl;
	Shader shader;
	Mesh quad;
	Texture texture;
	SpriteSheet sheet;
	glm::vec2 worldSize;
	glm::mat4 projection;

	explicit Impl(const EngineConfig& config)
		: window{ config.title, config.width, config.height }
		, gl{ window, config.vsync }
		, shader{ kVertexShader, kFragmentShader }
		, quad{ std::vector<float>{ -0.5f, -0.5f, 0.0f, 1.0f,
		0.5f, -0.5f, 1.0f, 1.0f,
		0.5f,  0.5f, 1.0f, 0.0f,  
		-0.5f, 0.5f, 0.0f, 0.0f }, std::vector<unsigned int>{ 0, 1, 2, 2, 3, 0 } }
		, texture{ kTestTexture }
		, sheet{ .columns = kTestColumns, .rows = kTestRows }
		, worldSize{ static_cast<float>(config.width), static_cast<float>(config.height) }
		, projection{ glm::ortho(0.0f, worldSize.x, 0.0f, worldSize.y) }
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

	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

	impl->shader.use();
	impl->shader.setMat4("projection", impl->projection);
	impl->shader.setInt("tex", 0);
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

		const float time = static_cast<float>(SDL_GetTicks()) / 1000.0f;
		const float frame = static_cast<int>(time * 8.0f) % impl->sheet.frameCount();

		const float frameWidth = static_cast<float>(impl->texture.width()) / static_cast<float>(impl->sheet.columns);
		const float frameHeight = static_cast<float>(impl->texture.height()) / static_cast<float>(impl->sheet.rows);

		constexpr float kScale = 3.0f;

		glm::mat4 model = glm::mat4(1.0f);
		model = glm::translate(model, glm::vec3{ impl->worldSize.x * 0.5f, impl->worldSize.y * 0.5f, 0.0f });
		model = glm::scale(model, glm::vec3{ frameWidth * kScale, frameHeight * kScale, 1.0f });

		glClearColor(0.05f, 0.05f, 0.12f, 1.0f);
		glClear(GL_COLOR_BUFFER_BIT);

		impl->shader.use();
		impl->shader.setMat4("model", model);
		impl->shader.setVec4("uvRect", impl->sheet.uvRect(frame));
		impl->texture.bind(0);
		impl->quad.draw();

		impl->gl.swapBuffers();
	}
}