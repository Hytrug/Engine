#pragma once

#include <vector>
#include <glad/glad.h>

class Mesh
{
public:
	Mesh(const std::vector<float>& positions, const std::vector<unsigned int>& indices);
	~Mesh();
	Mesh(const Mesh&) = delete;
	Mesh& operator=(const Mesh&) = delete;

	void draw() const;

private:
	GLuint vao{ 0 };
	GLuint vbo{ 0 };
	GLuint ebo{ 0 };
	GLsizei indexCount{ 0 };
};