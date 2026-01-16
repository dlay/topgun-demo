#pragma once

#include <SDL.h>
#include "glcontext.h"

class Application {
private:
	SDL_Window* _sdlWindow;
	GLContext* _glContext;
public:
	bool isRunning;

	Application(int width, int height);
	SDL_Window* getWindow();
	void addContext(GLContext* context);
	void handleEvents();
	~Application();
};