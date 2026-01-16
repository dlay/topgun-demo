#include "billboard.h"
#include <vector>
#include <iostream>
#include <stdexcept>
#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>
#include "../util/utils.h"
#include "../config.h"
#include "../util/image.h"
#include "path.h"

Billboard::Billboard():
	_vertexArrayObject(0), _program(0), _modelMatrix(1.f), _texId(0),
	_width(0), _height(0), _scaleSize(1.f)
{
}

void Billboard::init(const char* path, float scaleSize)
{
	Image texImage = Image(path);
	_scaleSize = scaleSize;
	_width = texImage.width;
	_height = texImage.height;

	glGenTextures(1, &_texId);
	glBindTexture(GL_TEXTURE_2D, _texId);

	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);

	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, texImage.width, texImage.height, 0, GL_RGBA, GL_UNSIGNED_BYTE, texImage.data);

	glGenerateMipmap(GL_TEXTURE_2D);


	std::vector<glm::vec3> positions;
	std::vector<glm::vec2> texCoords;

	// debug plane model
	glm::vec3 bottomLeft = glm::vec3(0.f, 0.f, 0.f);
	glm::vec3 bottomRight = glm::vec3(1.f, 0.f, 0.f);
	glm::vec3 topLeft = glm::vec3(0.f, 1.f, 0.f);
	glm::vec3 topRight = glm::vec3(1.f, 1.f, 0.f);
	positions.push_back(bottomLeft);
	positions.push_back(bottomRight);
	positions.push_back(topRight);
	positions.push_back(bottomLeft);
	positions.push_back(topRight);
	positions.push_back(topLeft);
	texCoords.push_back(glm::vec2(0.f, 0.f));
	texCoords.push_back(glm::vec2(1.f, 0.f));
	texCoords.push_back(glm::vec2(1.f, 1.f));
	texCoords.push_back(glm::vec2(0.f, 0.f));
	texCoords.push_back(glm::vec2(1.f, 1.f));
	texCoords.push_back(glm::vec2(0.f, 1.f));

	// create VAO
	if (_vertexArrayObject == 0)
		glGenVertexArrays(1, &_vertexArrayObject);
	glBindVertexArray(_vertexArrayObject);

	GLuint positionBuffer;
	glGenBuffers(1, &positionBuffer);
	glBindBuffer(GL_ARRAY_BUFFER, positionBuffer);
	glBufferData(GL_ARRAY_BUFFER, positions.size() * 3 * sizeof(float), positions.data(), GL_STATIC_DRAW);
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 0, 0);
	glEnableVertexAttribArray(0);

	GLuint texCoordsBuffer;
	glGenBuffers(1, &texCoordsBuffer);
	glBindBuffer(GL_ARRAY_BUFFER, texCoordsBuffer);
	glBufferData(GL_ARRAY_BUFFER, texCoords.size() * 2 * sizeof(float), texCoords.data(), GL_STATIC_DRAW);
	glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 0, 0);
	glEnableVertexAttribArray(1);

	glBindVertexArray(0);
	glDeleteBuffers(1, &positionBuffer);
	glDeleteBuffers(1, &texCoordsBuffer);

	if (!util::verifyGLError()) {
		throw std::runtime_error("billboard init error.");
	}

	// create shader program
	_program = glCreateProgram();
	GLuint vs = util::compileShader(GL_VERTEX_SHADER, util::getShaderFromFile("shader/billboard.vs.glsl"));
	GLuint fs = util::compileShader(GL_FRAGMENT_SHADER, util::getShaderFromFile("shader/billboard.fs.glsl"));
	glAttachShader(_program, vs);
	glAttachShader(_program, fs);
	glLinkProgram(_program);

	util::verifyProgram(_program, "billboard");
}

void Billboard::draw(glm::mat4 viewMatrix, glm::mat4 projectionMatrix)
{
	glUseProgram(_program);

	glActiveTexture(GL_TEXTURE0);
	glBindTexture(GL_TEXTURE_2D, _texId);
	glUniform1i(glGetUniformLocation(_program, "uQuadTex"), 0);

	glBindVertexArray(_vertexArrayObject);

	glUniform2f(glGetUniformLocation(_program, "uSize"), _width * _scaleSize, _height * _scaleSize);

	glUniform1f(glGetUniformLocation(_program, "uAnim"), Config::animationPos);
	glUniformMatrix4fv(glGetUniformLocation(_program, "uProjection"), 1, GL_FALSE, glm::value_ptr(projectionMatrix));
	glUniformMatrix4fv(glGetUniformLocation(_program, "uView"), 1, GL_FALSE, glm::value_ptr(viewMatrix));
	glUniformMatrix4fv(glGetUniformLocation(_program, "uModel"), 1, GL_FALSE, glm::value_ptr(_modelMatrix));

	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
	glDepthMask(GL_FALSE);

	glDrawArrays(GL_TRIANGLES, 0, 6);

	glDisable(GL_BLEND);
	glDepthMask(GL_TRUE);

	glBindVertexArray(0);

	if (!util::verifyGLError()) {
		throw std::runtime_error("billboard draw error.");
	}
}

void Billboard::update()
{
	// get position, direction, normals from spline generator

	// all of this is mostly gonna be tweaked/removed
	// glm::vec3 pos = glm::vec3(Config::animationPos, glm::sin(10 * Config::animationPos), glm::cos(10 * Config::animationPos));
	int tVal = Config::animationPos * 10000;
	// std::cout << tVal << std::endl;
	glm::vec3 pos = Path::calcPathPos(tVal, 10000);
	// pos = pos * glm::vec3(1000.f, 10.f, 10.f);

	// _modelMatrix = glm::translate(glm::mat4(1.f), glm::vec3(0.f, 53.f, 300.f));
	_modelMatrix = glm::translate(glm::mat4(1.f), glm::vec3(-10.f, 20.f, -10.f));
	_modelMatrix = glm::translate(_modelMatrix, pos);
	// _modelMatrix = glm::scale(_modelMatrix, glm::vec3(5.f, 5.f, 5.f));
}

Billboard::~Billboard()
{
	if (_vertexArrayObject != 0 || _program != 0) {
		glDeleteTextures(1, &_texId);
		glDeleteVertexArrays(1, &_vertexArrayObject);
		glDeleteProgram(_program);
	}
}
