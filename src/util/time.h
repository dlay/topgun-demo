#pragma once
#include <SDL.h>

// class to calculate and distribute the delta time in ms
class Time {
private:
	static Uint64 _lastStep;
	static float _deltaTime;
public:
	static float getDeltaTime();
	static void start();
	static void restart();
};
