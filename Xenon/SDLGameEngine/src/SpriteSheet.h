#pragma once

#include <glm/glm.hpp>

struct SpriteSheet
{
	int columns = 1;
	int rows = 1;

	int frameCount() const { return columns * rows; }

	glm::vec4 uvRect(int frame) const
	{
		const int column = frame % columns;
		const int row = frame / columns;

		const float frameU = 1.0f / static_cast<float>(columns);
		const float frameV = 1.0f / static_cast<float>(rows);

		return glm::vec4{ static_cast<float>(column) * frameU,
		static_cast<float>(row) * frameV,
		frameU,
		frameV };
	}
};