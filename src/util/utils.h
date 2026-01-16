#pragma once
#include <string>
#include <glad/glad.h>

namespace util {
	GLuint compileShader(GLuint shaderType, const std::string& source);
	std::string getShaderFromFile(const std::string& path);
	bool verifyGLError();
	bool verifyProgram(GLuint program, std::string name);
}
