#include "camera.h"
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtx/rotate_vector.hpp>
#include <iostream>
#include "../config.h"
#include "../util/time.h"

Camera::Camera(glm::vec3 startPos, bool lockToPlane, glm::vec3 planePos) :
	_fov(50.f), _projNear(0.1f), _projFar(100000.f),
	_movementSpeed(0.5f), _turnSpeed(0.01f),
	_eye(startPos), _lockToPlane(lockToPlane)
{
	_direction = glm::normalize(planePos - _eye);
	_right = glm::normalize(glm::cross(_direction, glm::vec3(0.f, 1.f, 0.f)));
	_up = glm::normalize(glm::cross(_right, _direction));

	_aspectRatio = (float)Config::windowWidth / (float)Config::windowHeight;
}

Camera::~Camera()
{
}

glm::mat4 Camera::getProjectionMatrix() const
{
	return glm::perspective(glm::radians(_fov), _aspectRatio, _projNear, _projFar);
}

glm::mat4 Camera::getViewMatrix() const
{
	return glm::lookAt(_eye, _eye + _direction, _up);
}

glm::vec3 Camera::getPosition() const
{
	return _eye;
}

glm::vec3 Camera::getUp() const
{
	return _up;
}

// these are only here for debug purposes, to move around the scene with a camera
void Camera::moveForward()
{
	_eye = _eye + _direction * _movementSpeed * Time::getDeltaTime();
}

void Camera::moveBackward()
{
	_eye = _eye - _direction * _movementSpeed * Time::getDeltaTime();
}

void Camera::moveLeft()
{
	_eye = _eye - _right * _movementSpeed * Time::getDeltaTime();
}

void Camera::moveRight()
{
	_eye = _eye + _right * _movementSpeed * Time::getDeltaTime();
}

void Camera::turn(int x, int y)
{
	if (x != 0) {
		float turnX = -x * _turnSpeed * Time::getDeltaTime();
		_direction = glm::rotate(_direction, glm::radians(turnX), glm::vec3(0.f, 1.f, 0.f));
		_up = glm::rotate(_up, glm::radians(turnX), glm::vec3(0.f, 1.f, 0.f));
		_right = glm::rotate(_right, glm::radians(turnX), glm::vec3(0.f, 1.f, 0.f));
	}
	
	if (y != 0) {
		float turnY = -y * _turnSpeed * Time::getDeltaTime();
		_direction = glm::rotate(_direction, glm::radians(turnY), _right);
		_up = glm::rotate(_up, glm::radians(turnY), _right);
	}
	// std::cout << _eye.x << "," << _eye.y << "," << _eye.z << std::endl;
}

bool Camera::canMove()
{
	return !_lockToPlane;
}

void Camera::update(bool move, glm::vec3 newPos, glm::vec3 planePos)
{
	if (move)
		_eye = newPos;
	if (_lockToPlane) {
		_direction = glm::normalize(planePos - _eye);
		_right = glm::normalize(glm::cross(_direction, glm::vec3(0.f, 1.f, 0.f)));
		_up = glm::normalize(glm::cross(_right, _direction));
	}
}
