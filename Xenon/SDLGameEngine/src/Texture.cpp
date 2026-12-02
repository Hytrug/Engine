#include "Texture.h"

#include <cstdint>
#include <memory>
#include "Platform.h"

namespace
{
	using SurfacePtr = std::unique_ptr<SDL_Surface, decltype(&SDL_DestroySurface)>;

	std::string assetPath(const std::string& filename)
	{
		const char* base = SDL_GetBasePath();
		return std::string(base != nullptr ? base : "") + "assets/" + filename;
	}
}

Texture::Texture(const std::string& filename)
{
	const std::string path = assetPath(filename);

	SurfacePtr loaded{ SDL_LoadBMP(path.c_str()), SDL_DestroySurface };
	if (!loaded)
		throw InitError("Failed to load " + path + ": " + SDL_GetError());

	SurfacePtr image{ SDL_ConvertSurface(loaded.get(), SDL_PIXELFORMAT_RGBA32), SDL_DestroySurface };
	if (!image)
		throw InitError("Failed to convert " + path + ": " + SDL_GetError());

	widthPx = image->w;
	heightPx = image->h;

	for (int y = 0; y < image->h; ++y)
	{
		auto* row = static_cast<std::uint8_t*>(image->pixels) + y * image->pitch;
		for (int x = 0; x < image->w; ++x)
		{
			std::uint8_t* pixel = row + x * 4;
			if (pixel[0] == 255 && pixel[1] == 0 && pixel[2] == 255)
				pixel[0] = pixel[1] = pixel[2] = pixel[3] = 0;
		}
	}

	glGenTextures(1, &id);
	glBindTexture(GL_TEXTURE_2D, id);

	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, widthPx, heightPx, 0, GL_RGBA, GL_UNSIGNED_BYTE, image->pixels);
}

Texture::~Texture()
{
	glDeleteTextures(1, &id);
}

void Texture::bind(unsigned int unit) const
{
	glActiveTexture(static_cast<GLenum>(GL_TEXTURE0 + unit));
	glBindTexture(GL_TEXTURE_2D, id);
}