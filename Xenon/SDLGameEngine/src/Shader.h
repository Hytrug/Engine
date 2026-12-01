#pragma once

#include <string>
#include <glad/glad.h>

class Shader
{
public:
	Shader(const std::string& vertexSource, const std::string& fragmentSource);
	~Shader();
	Shader(const Shader&) = delete;
	Shader& operator=(const Shader&) = delete;

	void use() const;

private:
	GLuint program{ 0 };
};