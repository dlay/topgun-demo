#pragma once
#include <glm/glm.hpp>

class Camera {
private:
	glm::vec3 _eye;
	glm::vec3 _direction;
	glm::vec3 _up;
	glm::vec3 _right;
	float _fov;
	float _aspectRatio;
	float _projNear;
	float _projFar;
	float _movementSpeed;
	float _turnSpeed;

	bool _lockToPlane;
public:
	Camera(glm::vec3 startPos, bool lockToPlane = false, glm::vec3 planePos = glm::vec3(1.f));
	~Camera();
	glm::mat4 getProjectionMatrix() const;
	glm::mat4 getViewMatrix() const;
	glm::vec3 getPosition() const;
	glm::vec3 getUp() const;

	// for manual control
	void moveForward();
	void moveBackward();
	void moveLeft();
	void moveRight();
	void turn(int x, int y);

	// for scene control
	bool canMove();
	void update(bool move, glm::vec3 newPos, glm::vec3 planePos);
};