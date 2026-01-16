#include <iostream>
#include "src/application.h"
#include "src/glcontext.h"
#include "src/config.h"
#include "src/util/time.h"

#undef main


int main() {
    Application app = Application(Config::windowWidth, Config::windowHeight);

    GLContext glContext = GLContext(app.getWindow());
    app.addContext(&glContext);
    glContext.init();

    Time::start();
    // main loop
    while (app.isRunning) {
        Time::restart();
        try
        {
            app.handleEvents();
            glContext.draw();
            glContext.update();
        }
        catch (const std::exception& e)
        {
            std::cerr << e.what() << std::endl;
            return EXIT_FAILURE;
        }
    }

    return EXIT_SUCCESS;
}