#include "time.h"

Uint64 Time::_lastStep = 0;
float Time::_deltaTime = 0.001f;
float Time::getDeltaTime()
{
	return Time::_deltaTime;
}

void Time::start()
{
	Time::_lastStep = SDL_GetPerformanceCounter();
}

void Time::restart()
{
	Uint64 now = SDL_GetPerformanceCounter();
	Time::_deltaTime = (now - Time::_lastStep)*1000 / (float)SDL_GetPerformanceFrequency();
	Time::_lastStep = now;
}
