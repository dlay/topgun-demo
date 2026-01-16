#include "emitter.h"
#include <iostream>
#include <algorithm>
#include <stdexcept>
#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <glm/gtc/random.hpp>
#include <glm/gtx/norm.hpp>
#include "../util/utils.h"
#include "../config.h"
#include "../util/image.h"

// this is kinda bad design but it works as long as we only ever use this texture
Image ParticleEmitter::texImage = Image("images/smoke-particle-texture.png");

ParticleEmitter::ParticleEmitter(glm::vec3 emitPosition, glm::vec3 emitDirection, float emitAngle, float partSpeed, float partLife, float partSize) :
	_vertexArrayObject(0), _program(0), _modelMatrix(1.f), _texId(0), _particleBuffer(0), _particleDataBuffer(0), _maxParticles(10000),
	_pos(emitPosition), _direction(emitDirection), _angle(emitAngle),
	_partSpeed(partSpeed), _partLife(partLife), _partSize(partSize), _lastAliveParticle(0), _particlesAlive(0)

{
	for (unsigned i = 0; i < _maxParticles; i++) {
		_particles.push_back(Particle());
	}
}

void ParticleEmitter::loadTexture(std::string path) {
}

void ParticleEmitter::init()
{
	glGenTextures(1, &_texId);
	glBindTexture(GL_TEXTURE_2D, _texId);

	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);

	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, ParticleEmitter::texImage.width, ParticleEmitter::texImage.height, 0, GL_RGBA, GL_UNSIGNED_BYTE, ParticleEmitter::texImage.data);

	glGenerateMipmap(GL_TEXTURE_2D);

	std::vector<glm::vec3> positions;
	std::vector<glm::vec2> texCoords;

	positions.push_back(glm::vec3(-1.f, 1.f, 0.f));
	positions.push_back(glm::vec3(-1.f, -1.f, 0.f));
	positions.push_back(glm::vec3(1.f, 1.f, 0.f));
	positions.push_back(glm::vec3(1.f, -1.f, 0.f));
	texCoords.push_back(glm::vec2(0.f, 1.f));
	texCoords.push_back(glm::vec2(0.f, 0.f));
	texCoords.push_back(glm::vec2(1.f, 1.f));
	texCoords.push_back(glm::vec2(1.f, 0.f));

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

	glGenBuffers(1, &_particleBuffer);
	glBindBuffer(GL_ARRAY_BUFFER, _particleBuffer);
	glBufferData(GL_ARRAY_BUFFER, (size_t)_maxParticles * 3 * sizeof(float), NULL, GL_STREAM_DRAW);
	glVertexAttribPointer(2, 3, GL_FLOAT, GL_FALSE, 0, 0);
	glEnableVertexAttribArray(2);

	glGenBuffers(1, &_particleDataBuffer);
	glBindBuffer(GL_ARRAY_BUFFER, _particleDataBuffer);
	glBufferData(GL_ARRAY_BUFFER, (size_t)_maxParticles * 2 * sizeof(float), NULL, GL_STREAM_DRAW);
	glVertexAttribPointer(3, 2, GL_FLOAT, GL_FALSE, 0, 0);
	glEnableVertexAttribArray(3);

	glBindVertexArray(0);
	glDeleteBuffers(1, &positionBuffer);
	glDeleteBuffers(2, &texCoordsBuffer);

	if (!util::verifyGLError()) {
		throw std::runtime_error("emitter init error.");
	}

	// create shader program
	_program = glCreateProgram();
	GLuint vs = util::compileShader(GL_VERTEX_SHADER, util::getShaderFromFile("shader/particle.vs.glsl"));
	GLuint fs = util::compileShader(GL_FRAGMENT_SHADER, util::getShaderFromFile("shader/particle.fs.glsl"));
	glAttachShader(_program, vs);
	glAttachShader(_program, fs);
	glLinkProgram(_program);

	util::verifyProgram(_program, "emitter");
}

void ParticleEmitter::draw(glm::mat4 viewMatrix, glm::mat4 projectionMatrix)
{
	// buffer orphaning
	glBindBuffer(GL_ARRAY_BUFFER, _particleBuffer);
	glBufferData(GL_ARRAY_BUFFER, (size_t)_maxParticles * 3 * sizeof(float), NULL, GL_STREAM_DRAW);
	glBufferSubData(GL_ARRAY_BUFFER, 0, _gParticlePos.size() * 3 * sizeof(float), _gParticlePos.data());

	glBindBuffer(GL_ARRAY_BUFFER, _particleDataBuffer);
	glBufferData(GL_ARRAY_BUFFER, (size_t)_maxParticles * 2 * sizeof(float), NULL, GL_STREAM_DRAW);
	glBufferSubData(GL_ARRAY_BUFFER, 0, _gParticleData.size() * 2 * sizeof(float), _gParticleData.data());

	glUseProgram(_program);

	glActiveTexture(GL_TEXTURE0);
	glBindTexture(GL_TEXTURE_2D, _texId);
	glUniform1i(glGetUniformLocation(_program, "uQuadTex"), 0);

	glBindVertexArray(_vertexArrayObject);

	glUniform1f(glGetUniformLocation(_program, "uLifespan"), _partLife);
	glUniform1f(glGetUniformLocation(_program, "uSize"), _partSize);
	glUniformMatrix4fv(glGetUniformLocation(_program, "uProjection"), 1, GL_FALSE, glm::value_ptr(projectionMatrix));
	glUniformMatrix4fv(glGetUniformLocation(_program, "uView"), 1, GL_FALSE, glm::value_ptr(viewMatrix));
	glUniformMatrix4fv(glGetUniformLocation(_program, "uModel"), 1, GL_FALSE, glm::value_ptr(_modelMatrix));

	glVertexAttribDivisor(0, 0);
	glVertexAttribDivisor(1, 0);
	glVertexAttribDivisor(2, 1);
	glVertexAttribDivisor(3, 1);

	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
	glDepthMask(GL_FALSE);

	glDrawArraysInstanced(GL_TRIANGLE_STRIP, 0, 4, _particlesAlive);

	glDisable(GL_BLEND);
	glDepthMask(GL_TRUE);

	glBindVertexArray(0);

	if (!util::verifyGLError()) {
		throw std::runtime_error("emitter draw error.");
	}
}

void ParticleEmitter::updatePosition(glm::vec3 newPos)
{
	_pos = newPos;
}

void ParticleEmitter::update(float deltaTime, glm::vec3 camPos)
{
	generateParticles(1);
	simulateParticles(deltaTime, camPos);
}

ParticleEmitter::~ParticleEmitter()
{
	glDeleteTextures(1, &_texId);
	glDeleteBuffers(2, &_particleBuffer);
	glDeleteBuffers(3, &_particleDataBuffer);
	glDeleteVertexArrays(1, &_vertexArrayObject);
	glDeleteProgram(_program);
}

int ParticleEmitter::firstDeadParticle()
{
	for (unsigned i = _lastAliveParticle; i < _maxParticles; ++i) {
		if (_particles[i].life < 0) {
			_lastAliveParticle = i;
			return i;
		}
	}
	for (unsigned i = 0; i < _lastAliveParticle; ++i) {
		if (_particles[i].life < 0) {
			_lastAliveParticle = i;
			return i;
		}
	}
	_lastAliveParticle = 0;
	return -1;
}

void ParticleEmitter::generateParticles(unsigned count)
{
	for (unsigned i = 0; i < count; i++) {
		int index = firstDeadParticle();
		if (index < 0)
			return;
		_particles[index].pos = _pos + glm::ballRand(0.2f);
		_particles[index].direction = rndVecDirection(_direction, _angle);
		_particles[index].life = _partLife;
		_particles[index].rotation = glm::linearRand<float>(0.f, 360.f);
	}
}

void ParticleEmitter::simulateParticles(float deltaTime, glm::vec3 camPos)
{
	_gParticlePos.clear();
	_gParticleData.clear();
	_particlesAlive = 0;
	for (unsigned i = 0; i < _maxParticles; i++) {
		Particle& particle = _particles[i];
		if (particle.life > 0.f) {
			particle.life -= deltaTime / 1000.f;
			if (particle.life > 0.f) {
				particle.pos += particle.direction * _partSpeed * deltaTime;
				_gParticlePos.push_back(particle.pos);
				particle.rotation = particle.rotation + 0.001f * deltaTime;
				particle.rotation = fmod(particle.rotation, 360.f);
				_gParticleData.push_back(glm::vec2(particle.rotation, particle.life));
				particle.camDistance = glm::length2(particle.pos - camPos);
			} else {
				particle.camDistance = -1.f;
			}
			_particlesAlive++;
		}
	}

	std::sort(&_particles[0], &_particles[_maxParticles-1]);
}

glm::vec3 ParticleEmitter::rndVecDirection(const glm::vec3& v, float angle)
{
	glm::vec3 r = glm::normalize(glm::vec3(-v.y, v.x, 0.f));
	glm::mat4 rot = glm::rotate(glm::mat4(1.f), glm::linearRand(0.f, 360.f), v);
	glm::vec4 nr = glm::normalize(rot * glm::vec4(r, 1));
	return glm::normalize(v + glm::vec3(nr) * glm::linearRand(0.f, 0.5f));

	float radius = glm::length(v);
	float theta = glm::acos(v.y / radius);
	float phi = glm::atan(v.z, v.x);

	theta += glm::linearRand<float>(-angle, angle);
	phi += glm::linearRand<float>(-angle*3.1415f, angle* 3.1415f);

	glm::vec3 dir = glm::vec3();
	dir.x = radius * glm::sin(theta) * glm::cos(phi);
	dir.y = radius * glm::cos(theta);
	dir.z = radius * glm::sin(theta) * glm::sin(phi);

	return dir;
}
