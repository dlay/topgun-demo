#include "target.h"
#include <vector>
#include <iostream>
#include <stdexcept>
#include <glm/gtc/type_ptr.hpp>
#include "../util/utils.h"

Target::Target(glm::vec3 position, float boxScale, float explosionScale, float explosionSpeed, unsigned explosionRes) :
	_boxVAO(0), _explosionVAO(0), _program(0), _indicesCount(0), _targetDestroyed(false),
	_modelMatrix(1.f), _position(position), _boxScale(boxScale),
	_explosionScale(explosionScale), _explosionSpeed(explosionSpeed), _explosionRes(explosionRes)
{
	_modelMatrix = glm::translate(glm::mat4(1.f), _position);
}

void Target::init()
{
	std::vector<glm::vec3> positionsBox;
	positionsBox.push_back(glm::vec3(-1.0f, -1.0f, -1.0f));
	positionsBox.push_back(glm::vec3(-1.0f, -1.0f, 1.0f));
	positionsBox.push_back(glm::vec3(-1.0f, 1.0f, 1.0f));
	positionsBox.push_back(glm::vec3(1.0f, 1.0f, -1.0f));
	positionsBox.push_back(glm::vec3(-1.0f, -1.0f, -1.0f));
	positionsBox.push_back(glm::vec3(-1.0f, 1.0f, -1.0f));
	positionsBox.push_back(glm::vec3(1.0f, -1.0f, 1.0f));
	positionsBox.push_back(glm::vec3(-1.0f, -1.0f, -1.0f));
	positionsBox.push_back(glm::vec3(1.0f, -1.0f, -1.0f));
	positionsBox.push_back(glm::vec3(1.0f, 1.0f, -1.0f));
	positionsBox.push_back(glm::vec3(1.0f, -1.0f, -1.0f));
	positionsBox.push_back(glm::vec3(-1.0f, -1.0f, -1.0f));
	positionsBox.push_back(glm::vec3(-1.0f, -1.0f, -1.0f));
	positionsBox.push_back(glm::vec3(-1.0f, 1.0f, 1.0f));
	positionsBox.push_back(glm::vec3(-1.0f, 1.0f, -1.0f));
	positionsBox.push_back(glm::vec3(1.0f, -1.0f, 1.0f));
	positionsBox.push_back(glm::vec3(-1.0f, -1.0f, 1.0f));
	positionsBox.push_back(glm::vec3(-1.0f, -1.0f, -1.0f));
	positionsBox.push_back(glm::vec3(-1.0f, 1.0f, 1.0f));
	positionsBox.push_back(glm::vec3(-1.0f, -1.0f, 1.0f));
	positionsBox.push_back(glm::vec3(1.0f, -1.0f, 1.0f));
	positionsBox.push_back(glm::vec3(1.0f, 1.0f, 1.0f));
	positionsBox.push_back(glm::vec3(1.0f, -1.0f, -1.0f));
	positionsBox.push_back(glm::vec3(1.0f, 1.0f, -1.0f));
	positionsBox.push_back(glm::vec3(1.0f, -1.0f, -1.0f));
	positionsBox.push_back(glm::vec3(1.0f, 1.0f, 1.0f));
	positionsBox.push_back(glm::vec3(1.0f, -1.0f, 1.0f));
	positionsBox.push_back(glm::vec3(1.0f, 1.0f, 1.0f));
	positionsBox.push_back(glm::vec3(1.0f, 1.0f, -1.0f));
	positionsBox.push_back(glm::vec3(-1.0f, 1.0f, -1.0f));
	positionsBox.push_back(glm::vec3(1.0f, 1.0f, 1.0f));
	positionsBox.push_back(glm::vec3(-1.0f, 1.0f, -1.0f));
	positionsBox.push_back(glm::vec3(-1.0f, 1.0f, 1.0f));
	positionsBox.push_back(glm::vec3(1.0f, 1.0f, 1.0f));
	positionsBox.push_back(glm::vec3(-1.0f, 1.0f, 1.0f));
	positionsBox.push_back(glm::vec3(1.0f, -1.0f, 1.0f));

	if (_boxVAO == 0)
		glGenVertexArrays(1, &_boxVAO);
	glBindVertexArray(_boxVAO);

	GLuint boxPositionBuffer;
	glGenBuffers(1, &boxPositionBuffer);
	glBindBuffer(GL_ARRAY_BUFFER, boxPositionBuffer);
	glBufferData(GL_ARRAY_BUFFER, positionsBox.size() * 3 * sizeof(float), positionsBox.data(), GL_STATIC_DRAW);
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 0, 0);
	glEnableVertexAttribArray(0);

	glBindVertexArray(0);
	glDeleteBuffers(1, &boxPositionBuffer);


	std::vector<glm::vec3> positions;
	std::vector<unsigned int> indices;
	for (unsigned i = 0; i <= _explosionRes; i++) {
		float ty = static_cast<float>(i) / _explosionRes;
		float lat = ty * glm::pi<float>();
		for (unsigned j = 0; j <= _explosionRes; j++) {
			float tx = static_cast<float>(j) / _explosionRes;
			float lon = tx * 2.f * glm::pi<float>() - glm::half_pi<float>();
			float sinlat = sin(lat);
			float coslat = cos(lat);
			float sinlon = sin(lon);
			float coslon = cos(lon);
			positions.push_back(glm::vec3(sinlat * coslon, coslat, sinlat * sinlon));
			if (i < _explosionRes && j < _explosionRes) {
				indices.push_back((i + 0) * (_explosionRes + 1) + (j + 0));
				indices.push_back((i + 0) * (_explosionRes + 1) + (j + 1));
				indices.push_back((i + 1) * (_explosionRes + 1) + (j + 0));
				indices.push_back((i + 0) * (_explosionRes + 1) + (j + 1));
				indices.push_back((i + 1) * (_explosionRes + 1) + (j + 1));
				indices.push_back((i + 1) * (_explosionRes + 1) + (j + 0));
			}
		}
	}

	_indicesCount = indices.size();

	if (_explosionVAO == 0)
		glGenVertexArrays(1, &_explosionVAO);
	glBindVertexArray(_explosionVAO);

	GLuint positionBuffer;
	glGenBuffers(1, &positionBuffer);
	glBindBuffer(GL_ARRAY_BUFFER, positionBuffer);
	glBufferData(GL_ARRAY_BUFFER, positions.size() * 3 * sizeof(float), positions.data(), GL_STATIC_DRAW);
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 0, 0);
	glEnableVertexAttribArray(0);

	GLuint indexBuffer;
	glGenBuffers(1, &indexBuffer);
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, indexBuffer);
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(unsigned int), indices.data(), GL_STATIC_DRAW);

	glBindVertexArray(0);
	glDeleteBuffers(1, &positionBuffer);
	glDeleteBuffers(1, &indexBuffer);

	_program = glCreateProgram();
	GLuint vs = util::compileShader(GL_VERTEX_SHADER, util::getShaderFromFile("shader/target.vs.glsl"));
	GLuint fs = util::compileShader(GL_FRAGMENT_SHADER, util::getShaderFromFile("shader/target.fs.glsl"));
	glAttachShader(_program, vs);
	glAttachShader(_program, fs);
	glLinkProgram(_program);

	util::verifyProgram(_program, "target");
}

void Target::draw(glm::mat4 viewMatrix, glm::mat4 projectionMatrix)
{
	glUseProgram(_program);

	if (_targetDestroyed) {
		glBindVertexArray(_explosionVAO);
	}
	else {
		glBindVertexArray(_boxVAO);
	}

	glUniform1i(glGetUniformLocation(_program, "uExplode"), _targetDestroyed);
	glUniformMatrix4fv(glGetUniformLocation(_program, "uProjection"), 1, GL_FALSE, glm::value_ptr(projectionMatrix));
	glUniformMatrix4fv(glGetUniformLocation(_program, "uView"), 1, GL_FALSE, glm::value_ptr(viewMatrix));
	glUniformMatrix4fv(glGetUniformLocation(_program, "uModel"), 1, GL_FALSE, glm::value_ptr(_modelMatrix));

	if (_targetDestroyed) {
		glDrawElements(GL_TRIANGLES, _indicesCount, GL_UNSIGNED_INT, 0);
	}
	else {
		glDrawArrays(GL_TRIANGLES, 0, 12*3);
	}

	glBindVertexArray(0);

	if (!util::verifyGLError()) {
		throw std::runtime_error("target draw error.");
	}
}

void Target::update(float deltaTime)
{
	if (_targetDestroyed && _explosionScale <= 50.f) {
		_explosionScale += _explosionSpeed * deltaTime;
		_modelMatrix = glm::translate(glm::mat4(1.f), _position);
		_modelMatrix = glm::scale(_modelMatrix, glm::vec3(_explosionScale));
	}
}

void Target::triggerExplosion()
{
	_targetDestroyed = true;
}

void Target::reset()
{
	_targetDestroyed = false;
	_explosionScale = 1.f;
	_modelMatrix = glm::translate(glm::mat4(1.f), _position);
}

glm::vec3 Target::getTargetPos()
{
	return _position;
}

Target::~Target()
{
	glDeleteVertexArrays(1, &_explosionVAO);
  glDeleteVertexArrays(1, &_boxVAO);
	glDeleteProgram(_program);
}
