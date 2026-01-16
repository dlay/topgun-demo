#pragma once
#include <glad/glad.h>
#include <memory>
#include <vector>
#include <glm/gtc/matrix_transform.hpp>
#include "billboard.h"
#include "rocket.h"
#include "target.h"

class Plane {
protected:
	GLuint _vertexArrayObject;
	GLuint _program;
	glm::mat4 _modelMatrix;
	Billboard _label;
	std::shared_ptr<Target> _target;
	std::vector<std::shared_ptr<Rocket>> _rockets;
	std::vector<unsigned int> _indices;
	int _numVerts; //Store number of vertices to draw.

public:
	Plane(std::shared_ptr<Target>& target);
	void init();
	void draw(glm::mat4 viewMatrix, glm::mat4 projectionMatrix);
	void update(float deltaTime, glm::vec3 camPos);
	void fireRocket();
	glm::vec3 getCurrentPosition();
	bool loadOBJ(
		const char *path,
		std::vector<glm::vec3> &out_vertices,
		std::vector<glm::vec2> &out_uvs,
		std::vector<glm::vec3> &out_normals);
	~Plane();
};