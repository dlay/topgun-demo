#include "terrain.h"
#include <vector>
#include <iostream>
#include <stdexcept>
#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>
#include "../util/utils.h"
#include "../config.h"
#include "../util/image.h"

Terrain::Terrain():
	_vertexArrayObject(0), _program(0), _modelMatrix(1.f),
	_indicesPerElement(0), _numberOfElements(0)
{
	_tOffset = -20.f;
	//_tScale = 64.f / 256.f;
	_tScale = 64.f / 32.f;
	_radarHeight = 0.5f;
	_radarBoundary = glm::vec4(0.f, 0.f, 300.f, 200.f);
	_tCutoffPoint = 50.f;
	_tCutoffDirection = glm::vec2(1.f, 0.f);
}

void Terrain::init() {
	std::vector<glm::vec3> positions;
	std::vector<glm::vec3> normals;
	std::vector<glm::vec2> texcoords;
	std::vector<unsigned int> indices;

	// load heightmap
	Image img = Image("images/hm.png");

	// positions and indices for triangle strip along the image width
	for (int h = 0; h < img.height; h++) {
		for (int w = 0; w < img.width; w++) {
			unsigned char* pixel = img.data + (w + h * img.width) * img.ch;
			float height = (float)pixel[0];
			glm::vec3 pos = glm::vec3(h, height * _tScale + _tOffset, w);
			positions.push_back(pos);
			if (h < img.height - 1) {
				indices.push_back((h + 0) * img.width + w);
				indices.push_back((h + 1) * img.width + w);
			}
		}
	}

	// calculate normals
	int i = 0;
	for (int h = 0; h < img.height; h++) {
		for (int w = 0; w < img.width; w++) {
			glm::vec3 vT;
			if (h == 0) {
				vT = positions.at(i);
			} else {
				vT = positions.at(i - img.width);
			}
			glm::vec3 vB;
			if (h == img.height - 1) {
				vB = positions.at(i);
			} else {
				vB = positions.at(i + img.width);
			}
			glm::vec3 vL;
			if (w == 0) {
				vL = positions.at(i);
			} else {
				vL = positions.at(i - 1);
			}
			glm::vec3 vR;
			if (w == img.width - 1) {
				vR = positions.at(i);
			} else {
				vR = positions.at(i + 1);
			}
			glm::vec3 n2 = glm::cross(vL - vR, vT - vB);
			normals.push_back(glm::normalize(n2));
			i++;
		}
	}

	_indicesPerElement = img.width * 2;
	_numberOfElements = img.height - 1;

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

	GLuint normalsBuffer;
	glGenBuffers(1, &normalsBuffer);
	glBindBuffer(GL_ARRAY_BUFFER, normalsBuffer);
	glBufferData(GL_ARRAY_BUFFER, normals.size() * 3 * sizeof(float), normals.data(), GL_STATIC_DRAW);
	glVertexAttribPointer(1, 3, GL_FLOAT, GL_TRUE, 0, 0);
	glEnableVertexAttribArray(1);

	GLuint indexBuffer;
	glGenBuffers(1, &indexBuffer);
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, indexBuffer);
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(unsigned int), indices.data(), GL_STATIC_DRAW);

	glBindVertexArray(0);
	glDeleteBuffers(1, &positionBuffer);
	glDeleteBuffers(1, &normalsBuffer);
	glDeleteBuffers(1, &indexBuffer);

	if (!util::verifyGLError()) {
		throw std::runtime_error("terrain init error.");
	}

	// create shader program
	_program = glCreateProgram();
	GLuint vs = util::compileShader(GL_VERTEX_SHADER, util::getShaderFromFile("shader/terrain.vs.glsl"));
	GLuint fs = util::compileShader(GL_FRAGMENT_SHADER, util::getShaderFromFile("shader/terrain.fs.glsl"));
	glAttachShader(_program, vs);
	glAttachShader(_program, fs);
	glLinkProgram(_program);

	util::verifyProgram(_program, "terrain");
}

void Terrain::draw(glm::mat4 viewMatrix, glm::mat4 projectionMatrix) {
	glUseProgram(_program);

	glUniform3f(glGetUniformLocation(_program, "sunPos"),
		Config::sunPosition.x,
		Config::sunPosition.y,
		Config::sunPosition.z);

	glBindVertexArray(_vertexArrayObject);

	//debug
	_tCutoffPoint = Config::cutoffPos;

	glUniform1f(glGetUniformLocation(_program, "uOffset"), _tOffset);
	glUniform1f(glGetUniformLocation(_program, "uScale"), _tScale);
	glUniform1f(glGetUniformLocation(_program, "uRadarHeight"), _radarHeight);
	glUniform4fv(glGetUniformLocation(_program, "uRadarBoundary"), 1, glm::value_ptr(_radarBoundary));
	glUniform1f(glGetUniformLocation(_program, "uCutoffPoint"), _tCutoffPoint);
	glUniform2f(glGetUniformLocation(_program, "uCutoffDirection"), _tCutoffDirection.x, _tCutoffDirection.y);

	glUniformMatrix4fv(glGetUniformLocation(_program, "uProjection"), 1, GL_FALSE, glm::value_ptr(projectionMatrix));
	glUniformMatrix4fv(glGetUniformLocation(_program, "uView"), 1, GL_FALSE, glm::value_ptr(viewMatrix));
	glUniformMatrix4fv(glGetUniformLocation(_program, "uModel"), 1, GL_FALSE, glm::value_ptr(_modelMatrix));

	// glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);

	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

	// draw triangle strips of length width along the height axis
	for (unsigned el = 0; el < _numberOfElements; el++) {
		void* offset = (void*)((_indicesPerElement) * el * sizeof(unsigned int));
		glDrawElements(GL_TRIANGLE_STRIP, _indicesPerElement, GL_UNSIGNED_INT, offset);
	}
	glBindVertexArray(0);

	glDisable(GL_BLEND);

	if (!util::verifyGLError()) {
		throw std::runtime_error("terrain draw error.");
	}
}

Terrain::~Terrain()
{
	glDeleteVertexArrays(1, &_vertexArrayObject);
	glDeleteProgram(_program);
}
