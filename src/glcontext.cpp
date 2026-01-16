#include "glcontext.h"
#include <iostream>
#include <glad/glad.h>
#include "config.h"

GLContext::GLContext(SDL_Window* window)
{
    _window = window;

    // initialize opengl context
    _glContext = SDL_GL_CreateContext(window);

    if (_glContext == nullptr) {
        std::cout << "SDL_GLContext failed with error: " << SDL_GetError() << std::endl;
    }

    // initialize glad
    if (!gladLoadGLLoader(SDL_GL_GetProcAddress)) {
        std::cout << "glad was not initialized." << std::endl;
    }

    std::cout << "Version: " << glGetString(GL_VERSION) << std::endl;

    scene = std::make_shared<Scene>();
}

void GLContext::init()
{
    glViewport(0, 0, Config::windowWidth, Config::windowHeight);
    scene->init();
}

void GLContext::draw()
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glEnable(GL_DEPTH_TEST);
    glClearColor(0.1f, 0.1f, 0.1f, 1.f);

    scene->draw();
}

void GLContext::update()
{
    scene->update();
    SDL_GL_SwapWindow(_window);
}

GLContext::~GLContext()
{
    SDL_GL_DeleteContext(_glContext);
}
