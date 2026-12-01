#pragma once

#include <memory>
#include <string>

struct EngineConfig
{
	std::string title = "Game";
	int width = 800;
	int height = 600;
	bool vsync = true;
};

class Engine
{
public:
	explicit Engine(const EngineConfig& config);
	~Engine();

	Engine(const Engine&) = delete;
	Engine& operator=(const Engine&) = delete;

	void run();

private:
	struct Impl;
	std::unique_ptr<Impl> impl;
};