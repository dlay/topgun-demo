#pragma once

#include <memory>
#include <SDL.h>
#include "scene/scene.h"

class GLContext {
private:
	SDL_GLContext _glContext;
	SDL_Window* _window;

public:
	std::shared_ptr<Scene> scene;

	GLContext(SDL_Window* window);
	void init();
	void draw();
	void update();
	~GLContext();
};