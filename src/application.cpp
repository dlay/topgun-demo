#include "application.h"
#include <iostream>
#include "config.h"

Application::Application(int width, int height)
{
    // initialize SDL and set opengl parameters
    if (SDL_Init(SDL_INIT_EVERYTHING) > 0)
    {
        std::cout << "SDL_Init failed with error: " << SDL_GetError() << std::endl;
    }

    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 4);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 1);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
    SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1);
    SDL_GL_SetAttribute(SDL_GL_DEPTH_SIZE, 24);

    _sdlWindow = SDL_CreateWindow("Topgun Demo", 0, 0, width, height, SDL_WINDOW_OPENGL);

    if (_sdlWindow == nullptr) {
        std::cout << "SDL_Window failed with error: " << SDL_GetError() << std::endl;
    }

    isRunning = true;
    _glContext = nullptr;
}

SDL_Window* Application::getWindow()
{
    return _sdlWindow;
}

void Application::addContext(GLContext* context)
{
    _glContext = context;
}

void Application::handleEvents()
{
    // all user input is handled here
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
        // quits when X-ing the window
        if (event.type == SDL_QUIT) {
            isRunning = false;
        }
        if ((SDL_GetMouseState(nullptr, nullptr) & SDL_BUTTON(3)) && event.type == SDL_MOUSEMOTION) {
            _glContext->scene->activeCamera->turn(event.motion.xrel, event.motion.yrel);
        }
        if (event.type == SDL_KEYUP) {
            if (event.key.keysym.sym == SDLK_3) {
                Config::spawnRocket = true;
            }
        }
    }

    // camera movement for debugging
    const Uint8* state = SDL_GetKeyboardState(nullptr);
    if (state[SDL_SCANCODE_UP]) {
        if (_glContext->scene->activeCamera->canMove())
            _glContext->scene->activeCamera->moveForward();
    }
    if (state[SDL_SCANCODE_DOWN]) {
        if (_glContext->scene->activeCamera->canMove())
            _glContext->scene->activeCamera->moveBackward();
    }
    if (state[SDL_SCANCODE_LEFT]) {
        if (_glContext->scene->activeCamera->canMove())
            _glContext->scene->activeCamera->moveLeft();
    }
    if (state[SDL_SCANCODE_RIGHT]) {
        if (_glContext->scene->activeCamera->canMove())
            _glContext->scene->activeCamera->moveRight();
    }
    if (state[SDL_SCANCODE_1]) {
        Config::animationPos += 0.0007f;
        if (Config::animationPos > 1.f)
            Config::animationPos = 1.f;
    }
    if (state[SDL_SCANCODE_2]) {
        Config::animationPos -= 0.0007f;
        if (Config::animationPos < 0.f)
            Config::animationPos = 0.f;
    }
    if (state[SDL_SCANCODE_4]) {
        Config::cutoffPos -= 1.0f;
        if (Config::cutoffPos < 0.f)
            Config::cutoffPos = 0.f;
    }
    if (state[SDL_SCANCODE_5]) {
        Config::cutoffPos += 1.0f;
        if (Config::cutoffPos > 800.f)
            Config::cutoffPos = 800.f;
    }
    if (state[SDL_SCANCODE_7]) {
        _glContext->scene->animStart();
    }
    if (state[SDL_SCANCODE_8]) {
        _glContext->scene->animStop();
    }
    if (state[SDL_SCANCODE_9]) {
        _glContext->scene->animReset();
    }
}

Application::~Application()
{
    SDL_DestroyWindow(_sdlWindow);
    SDL_Quit();
}
