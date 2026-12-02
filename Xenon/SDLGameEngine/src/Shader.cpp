#include "Shader.h"

#include <glm/gtc/type_ptr.hpp>
#include "Platform.h"

namespace
{
	class ShaderStage
	{
	public:
		ShaderStage(GLenum type, const std::string& source)
		{
			shader = glCreateShader(type);

			const char* text = source.c_str();
			glShaderSource(shader, 1, &text, nullptr);
			glCompileShader(shader);

			GLint success = 0;
			glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
			if (!success)
			{
				char log[1024];
				glGetShaderInfoLog(shader, sizeof(log), nullptr, log);
				glDeleteShader(shader);
				throw InitError(std::string(type == GL_VERTEX_SHADER ? "Vertex" : "Fragment") + " shader compilation failed:\n" + log);
			}
		}

		~ShaderStage() { glDeleteShader(shader); }
		ShaderStage(const ShaderStage&) = delete;
		ShaderStage& operator=(const ShaderStage&) = delete;

		GLuint id() const { return shader; }

	private:
		GLuint shader{ 0 };
	};
}

Shader::Shader(const std::string& vertexSource, const std::string& fragmentSource)
{
	const ShaderStage vertex{ GL_VERTEX_SHADER, vertexSource };
	const ShaderStage fragment{ GL_FRAGMENT_SHADER, fragmentSource };

	program = glCreateProgram();
	glAttachShader(program, vertex.id());
	glAttachShader(program, fragment.id());
	glLinkProgram(program);

	GLint success = 0;
	glGetProgramiv(program, GL_LINK_STATUS, &success);
	if (!success)
	{
		char log[1024];
		glGetProgramInfoLog(program, sizeof(log), nullptr, log);
		glDeleteProgram(program);
		throw InitError(std::string("Shader program linking failed:\n") + log);
	}
}

Shader::~Shader()
{
	glDeleteProgram(program);
}

void Shader::use() const
{
	glUseProgram(program);
}

void Shader::setMat4(const std::string& name, const glm::mat4& value) const
{
	const GLint location = glGetUniformLocation(program, name.c_str());
	glUniformMatrix4fv(location, 1, GL_FALSE, glm::value_ptr(value));
}

void Shader::setVec4(const std::string& name, const glm::vec4& value) const
{
	glUniform4f(glGetUniformLocation(program, name.c_str()), value.x, value.y, value.z, value.w);
}

void Shader::setInt(const std::string& name, int value) const
{
	glUniform1i(glGetUniformLocation(program, name.c_str()), value);
}