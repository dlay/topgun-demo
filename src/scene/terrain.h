#pragma once
#include <glad/glad.h>
#include <glm/gtc/matrix_transform.hpp>

class Terrain {
protected:
	GLuint _vertexArrayObject;
	GLsizei _indicesPerElement;
	GLuint _numberOfElements;
	GLuint _program;
	glm::mat4 _modelMatrix;

	float _tOffset;
	float _tScale;
	float _radarHeight;
	glm::vec4 _radarBoundary;
	float _tCutoffPoint;
	glm::vec2 _tCutoffDirection;
public:
	Terrain();
	void init();
	void draw(glm::mat4 viewMatrix, glm::mat4 projectionMatrix);
	~Terrain();
};