#pragma once
#include <glad/glad.h>
#include <glm/gtc/matrix_transform.hpp>

class Billboard {
protected:
	GLuint _vertexArrayObject;
	GLuint _program;
	glm::mat4 _modelMatrix;
	int _width;
	int _height;
	float _scaleSize;
	GLuint _texId;
public:
	Billboard();
	void init(const char* path, float scaleSize);
	void draw(glm::mat4 viewMatrix, glm::mat4 projectionMatrix);
	void update();
	~Billboard();
};