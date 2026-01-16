#pragma once
#include <glm/glm.hpp>

class Config {
public:
	static int windowHeight;
	static int windowWidth;
	static glm::vec3 sunPosition;

	// debug
	static float animationPos;
	static bool spawnRocket;
	static float cutoffPos;
};