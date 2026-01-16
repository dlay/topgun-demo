#include "path.h"
#include <vector>
#include <iostream>
#include <stdexcept>
#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>
#include "../util/utils.h"
#include "../config.h"

Path::Path():
	_vertexArrayObject(0), _program(0), _modelMatrix(1.f),
	_lineThickness(2.5f)
{
}

// Pi constant.
const float PI = 3.14159265359;
// Height of curve.
const float sinAmpFactor = 150;
// Frequency of curve
const float sinFreqFactor = 20;
// Scale from [0,1] to [0,pathScaleFactor]
const float pathScaleFactor = 2000;
// How high to start path (y-axis).
const float pathBaseHeight = 10;
// How far in x direction to shift path
const float pathXShift = 2490;
// How far in z direction to shift path
const float pathZShift = 700;

glm::vec3 Path::calcPathPos(int t, float res)
{
	glm::vec3 pos;
	if (t < endFlatPhase)
	{
		// Straight line until endFlatPhase is reached.
		pos = glm::vec3(pathXShift + pathScaleFactor * t / res, pathBaseHeight, pathZShift);
	} else {
		// amplification will be reduced after first hump so path does not get as close to ground as before.
		float currentAmpFac = sinAmpFactor;
		// Phase is position of sine wave, should start at -PI/2, because is minimum that connects to straight line with tangent 0.
		float phase = sinFreqFactor * (t - endFlatPhase) / res - PI / 2;
		// curveY is y-component of path in path space. Will be increased after first hump to become steeper.
		float curveY = glm::sin(phase);
		// condition after first hump, when sine goes below 0 in path space.
		if (curveY < 0 && phase >= 0 && phase < 2 * PI) {
			// Reduce amplitude of wave in negative sine gradually using exponential, so it doesn't get low to ground.
			currentAmpFac = sinAmpFactor * exp(0.1f * curveY);
		// Increase more rapidly when leaving canyon.
		} else if (phase >= 2 * PI)
		{
			currentAmpFac = sinAmpFactor * exp(0.5f * curveY);
			
		}

		pos = glm::vec3(pathXShift + pathScaleFactor * t / res, pathBaseHeight + sinAmpFactor + currentAmpFac * curveY, pathZShift);
		// If halfway up second sine curve, continue along line tangent to sine curve.
		if (phase > 9 * PI / 4) {
			// First order Taylor expansion to draw tangent line from 45 degree (PI/4) phase.
			curveY = glm::sin(9 * PI / 4) + glm::cos(9 * PI / 4) * (phase - 9 * PI / 4) * exp(0.13 * (9 * PI / 4 - phase));
			// Continue increasing rapidly.
			currentAmpFac = sinAmpFactor * exp(0.5f * curveY);
			// Overwrite pos with taylor expansion value.
			pos = glm::vec3(pathXShift + pathScaleFactor * t / res, pathBaseHeight + sinAmpFactor + currentAmpFac * curveY, pathZShift);
		}
	}
	return pos;
}

// central differences tangent.
glm::vec3 Path::calcPathTangent(int t, float res)
{
	glm::vec3 tang;
	glm::vec3 tangNorm;
	if (t == 0)
	{
		tang = calcPathPos(1, res) - calcPathPos(0, res);
		tangNorm = glm::normalize(tang);
		return tangNorm;
	}
	if (t == res - 1)
	{
		tang = calcPathPos(res - 1, res) - calcPathPos(res - 2, res);
		tangNorm = glm::normalize(tang);
		return tangNorm;
	}
	tang = calcPathPos(t + 1, res) - calcPathPos(t - 1, res);
	tangNorm = glm::normalize(tang);
	return tangNorm;
}

// cross product of two close tangents is binormal. TODO: NEEDS TESTING!
glm::vec3 Path::calcPathBinormal(int t, float res)
{
	glm::vec3 binormal;
	glm::vec3 binormalNormed;

	if (calcPathTangent(t, res) == glm::vec3(1.f,0.f,0.f))
	{ //special case straight line part, set binormal manually.
		return glm::vec3(0.f, 0.f, 1.f);
	}
	if (t == 0)
	{
		binormal = glm::cross(calcPathTangent(1, res), calcPathTangent(0, res));
		binormalNormed = glm::normalize(binormal);
		return binormalNormed;
	}
	if (t == res - 1)
	{		
		binormal = glm::cross(calcPathTangent(res - 1, res), calcPathTangent(res - 2, res));
		binormalNormed = glm::normalize(binormal);
		return binormalNormed;
	}
	binormal = glm::cross(calcPathTangent(t + 1, res), calcPathTangent(t - 1, res));
	binormalNormed = glm::normalize(binormal);
	return binormalNormed;
}

// normal is cross product of binormal and tangent. TODO: NEEDS TESTING!
glm::vec3 Path::calcPathNormal(int t, float res)
{
	glm::vec3 normal;
	glm::vec3 normalNormed;
	normal = glm::cross(calcPathBinormal(t, res), calcPathTangent(t, res));
	normalNormed = glm::normalize(normal);
	return normalNormed;
}

void Path::init()
{
	std::vector<glm::vec3> positions;
	std::vector<glm::vec3> normals;

	// this will get mostly reworked once we can generate splines
	// loop for path, including flat and curved part.
	for (unsigned i = 0; i < resolution; i++)
	{
		// TODO: get position, direction and normal from spline generator
		glm::vec3 pos = calcPathPos(i, resolution);
		// TODO: Tangent and Normal need testing!
		glm::vec3 direction = calcPathTangent(i, resolution); // glm::vec3(1.f, 0.f, 0.f);
		// std::cout << "iter=" << i;
		// std::cout << "direction.x=" << direction.x << " y=" << direction.y << " z=" << direction.z;
		glm::vec3 normal = calcPathNormal(i, resolution); // glm::vec3(0.f, 1.f, 0.f);
		// std::cout << "normal.x=" << normal.x << " y=" << normal.y << " z=" << normal.z;

		// calculate bi-normal
		glm::vec3 biNormal = calcPathBinormal(i, resolution); //glm::normalize(glm::cross(direction, normal));
		// std::cout << "biNormal.x=" << biNormal.x << " y=" << biNormal.y << " z=" << biNormal.z;

		positions.push_back(pos);
		normals.push_back(normal);
	}
	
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

	glBindVertexArray(0);
	glDeleteBuffers(1, &positionBuffer);
	glDeleteBuffers(1, &normalsBuffer);

	if (!util::verifyGLError()) {
		throw std::runtime_error("path init error.");
	}

	// create shader program
	_program = glCreateProgram();
	GLuint vs = util::compileShader(GL_VERTEX_SHADER, util::getShaderFromFile("shader/path.vs.glsl"));
	GLuint gs = util::compileShader(GL_GEOMETRY_SHADER, util::getShaderFromFile("shader/path.gs.glsl"));
	GLuint fs = util::compileShader(GL_FRAGMENT_SHADER, util::getShaderFromFile("shader/path.fs.glsl"));
	glAttachShader(_program, vs);
	glAttachShader(_program, gs);
	glAttachShader(_program, fs);
	glLinkProgram(_program);

	util::verifyProgram(_program, "path");

	// some basic transforms to see the debug line, remove later
	// _modelMatrix = glm::translate(_modelMatrix, glm::vec3(0.f, 50.f, 300.f));
	// _modelMatrix = glm::scale(_modelMatrix, glm::vec3(1000.f, 10.f, 10.f));
}

void Path::draw(glm::mat4 viewMatrix, glm::mat4 projectionMatrix)
{
	glUseProgram(_program);

	glBindVertexArray(_vertexArrayObject);

	glUniform1f(glGetUniformLocation(_program, "uLineThickness"), _lineThickness);
	glUniform1f(glGetUniformLocation(_program, "uAnim"), Config::animationPos * resolution);
	glUniformMatrix4fv(glGetUniformLocation(_program, "uProjection"), 1, GL_FALSE, glm::value_ptr(projectionMatrix));
	glUniformMatrix4fv(glGetUniformLocation(_program, "uView"), 1, GL_FALSE, glm::value_ptr(viewMatrix));
	glUniformMatrix4fv(glGetUniformLocation(_program, "uModel"), 1, GL_FALSE, glm::value_ptr(_modelMatrix));

	// enable transparency for fragment shader
	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
	glDepthMask(GL_FALSE);

	// this line will transform into triangle_strip in the geometry shader
	glDrawArrays(GL_LINE_STRIP, 0, (GLsizei)resolution); // TODO: resolution as int maybe?

	glDisable(GL_BLEND);
	glDepthMask(GL_TRUE);

	glBindVertexArray(0);

	if (!util::verifyGLError()) {
		throw std::runtime_error("path draw error.");
	}
}

Path::~Path()
{
	glDeleteVertexArrays(1, &_vertexArrayObject);
	glDeleteProgram(_program);
}
