#pragma once
#include <glad/glad.h>
#include <vector>
#include <string>
#include <glm/gtc/matrix_transform.hpp>
#include "../util/image.h"

struct Particle {
	glm::vec3 pos;
	glm::vec3 direction;
	float rotation;
	float life;
	float camDistance;
	Particle() : pos(0.f), direction(0.f), rotation(0.f), life(-1.f), camDistance(-1.f) {}
	bool operator<(const Particle& that) const {
		return this->camDistance > that.camDistance;
	}
};

class ParticleEmitter {
private:
	GLuint _vertexArrayObject;
	GLuint _program;
	glm::mat4 _modelMatrix;
	GLuint _texId;
	static Image texImage;

	GLuint _particleBuffer;
	GLuint _particleDataBuffer;
	std::vector<glm::vec3> _gParticlePos;
	std::vector<glm::vec2> _gParticleData;
	unsigned _particlesAlive;

	glm::vec3 _pos;
	glm::vec3 _direction;
	float _angle;
	const unsigned _maxParticles;

	float _partSpeed;
	float _partLife;
	float _partSize;

	std::vector<Particle> _particles;
	unsigned _lastAliveParticle;
	int firstDeadParticle();
	void generateParticles(unsigned count);
	void simulateParticles(float deltaTime, glm::vec3 camPos);
	glm::vec3 rndVecDirection(const glm::vec3& v, float angle);

public:
	ParticleEmitter(glm::vec3 emitPosition, glm::vec3 emitDirection, float emitAngle, float partSpeed, float partLife, float partSize);
	static void loadTexture(std::string path);
	void init();
	void draw(glm::mat4 viewMatrix, glm::mat4 projectionMatrix);
	void updatePosition(glm::vec3 newPos);
	void update(float deltaTime, glm::vec3 camPos);
	~ParticleEmitter();
};