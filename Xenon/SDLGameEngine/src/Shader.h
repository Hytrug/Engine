#pragma once

#include <string>
#include <glad/glad.h>
#include <glm/glm.hpp>

class Shader
{
public:
	Shader(const std::string& vertexSource, const std::string& fragmentSource);
	~Shader();
	Shader(const Shader&) = delete;
	Shader& operator=(const Shader&) = delete;

	void use() const;

	void setMat4(const std::string& name, const glm::mat4& value) const;

	void setVec4(const std::string& name, const glm::vec4& value) const;

	void setInt(const std::string& name, int value) const;

private:
	GLuint program{ 0 };
};