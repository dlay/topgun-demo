#pragma once
#include <glad/glad.h>
#include <glm/gtc/matrix_transform.hpp>

class Target {
private:
	GLuint _program;
	GLuint _boxVAO;
	GLuint _explosionVAO;
	glm::mat4 _modelMatrix;
	unsigned _indicesCount;
	bool _targetDestroyed;
	glm::vec3 _position;
	float _boxScale;
	float _explosionScale;
	float _explosionSpeed;
	unsigned _explosionRes;
public:
	Target(glm::vec3 position, float boxScale = 1.0f, float explosionScale = 1.0f, float explosionSpeed = 0.01f, unsigned explosionRes = 60);
	void init();
	void draw(glm::mat4 viewMatrix, glm::mat4 projectionMatrix);
	void update(float deltaTime);
	void triggerExplosion();
	void reset();
	glm::vec3 getTargetPos();
	~Target();
};
