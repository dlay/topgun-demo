#include "utils.h"
#include <filesystem>
#include <iostream>
#include <fstream>

GLuint util::compileShader(GLuint shaderType, const std::string& source)
{
	GLuint shader = glCreateShader(shaderType);
	const GLchar* glsrc = source.c_str();
	glShaderSource(shader, 1, &glsrc, nullptr);
	glCompileShader(shader);
	GLint errStatus;
	glGetShaderiv(shader, GL_COMPILE_STATUS, &errStatus);
	if (errStatus != GL_TRUE) {
		std::cout << "compile error: " << source << std::endl;
		char log[512];
		glGetShaderInfoLog(shader, 512, NULL, log);
		std::cout << log << std::endl;
	}
	return shader;
}

std::string util::getShaderFromFile(const std::string& path) {
	std::string out = "";
	std::string line = "";
	std::ifstream file(path.c_str());

	if (file.is_open()) {
		while (std::getline(file, line)) {
			out += line + "\n";
		}
		file.close();
	}

	return out;
}

bool util::verifyGLError()
{
	GLint err = glGetError();
	if (err == GL_NO_ERROR)
		return true;
	std::cerr << "OpenGL Error Code: " << err << std::endl;
	return false;
}

bool util::verifyProgram(GLuint program, std::string name)
{
	GLint status;
	glGetProgramiv(program, GL_LINK_STATUS, &status);
	if (status != GL_TRUE) {
		std::cout << "program link error: " << name << std::endl;
		char log[512];
		glGetProgramInfoLog(program, 512, NULL, log);
		std::cout << log << std::endl;
		return false;
	}

	glValidateProgram(program);

	glGetProgramiv(program, GL_VALIDATE_STATUS, &status);
	if (status != GL_TRUE) {
		std::cout << "program validate error: " << name << std::endl;
		return false;
	}
	return true;
}
