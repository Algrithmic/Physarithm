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
            // update physics
            physarum_.UsePhysicsProgram();
            glDispatchCompute((NUM_ENTITIES + 255) / 256, 1, 1);
            glMemoryBarrier(GL_SHADER_STORAGE_BARRIER_BIT | GL_VERTEX_ATTRIB_ARRAY_BARRIER_BIT);
            
            // update graphics
            physarum_.UseGraphicsProgram();
            glPointSize(5.0f);
            glDrawArrays(GL_POINTS, 0, NUM_ENTITIES);

            glfwSwapBuffers(window_.Handle());
            glfwPollEvents(); // RESIZING BREAKS THINGS - FIX
        }
    }
}