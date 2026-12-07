#include <iostream>
#include <stdexcept>

extern "C" {
    #include "glad/glad.h"
    #include "glfw3.h"
}

#include "Core/Application.hpp"

namespace Core {
    static constexpr std::uint32_t NUM_ENTITIES = 500;

    Application::Application() :
        state_(State::UNINITIALIZED),
        window_("Physarithm"),
        physarum_(NUM_ENTITIES,
                  window_.FrameBufferWidth(),
                  window_.FrameBufferHeight()) {
    }

    void Application::Run() {
        while(!glfwWindowShouldClose(window_.Handle())) {
            glClear(GL_COLOR_BUFFER_BIT);
            
            glPointSize(5.0f);
            glDrawArrays(GL_POINTS, 0, NUM_ENTITIES);

            glfwSwapBuffers(window_.Handle());
            glfwPollEvents();
        }
    }
}