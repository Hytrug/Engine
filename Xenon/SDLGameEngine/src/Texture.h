#pragma once

#include <string>
#include <glad/glad.h>

class Texture
{
public:
	explicit Texture(const std::string& filename);
	~Texture();
	Texture(const Texture&) = delete;
	Texture& operator=(const Texture&) = delete;

	void bind(unsigned int unit = 0) const;

	int width() const { return widthPx; }
	int height() const { return heightPx; }

private:
	GLuint id{ 0 };
	int widthPx{ 0 };
	int heightPx{ 0 };
};