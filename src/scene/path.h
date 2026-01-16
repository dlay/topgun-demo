#pragma once
#include <glad/glad.h>
#include <glm/gtc/matrix_transform.hpp>

class Path {
protected:
	GLuint _vertexArrayObject;
	GLuint _program;
	glm::mat4 _modelMatrix;
	float _lineThickness;
public:
	Path();
	static glm::vec3 calcPathPos(int t, float res);
	static glm::vec3 calcPathTangent(int t, float res);
	static glm::vec3 calcPathBinormal(int t, float res);
	static glm::vec3 calcPathNormal(int t, float res);
	void init();
	void draw(glm::mat4 viewMatrix, glm::mat4 projectionMatrix);
	~Path();
	static const int endFlatPhase = 1500;
	static constexpr float resolution = 10000.0;
};
