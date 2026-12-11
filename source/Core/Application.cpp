#include <iostream>
#include <stdexcept>

extern "C" {
    #include "glad/glad.h"
    #include "glfw3.h"
}

#include "Core/Application.hpp"


namespace Core {
    static constexpr std::uint32_t NUM_ENTITIES = 512;

    Application::Application() :
        state_(State::UNINITIALIZED),
        window_("Physarithm"),
        physarum_(NUM_ENTITIES,
                  glm::vec2{window_.FrameBufferWidth(),
                            window_.FrameBufferHeight()}
                           ) {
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
            glfwPollEvents();
        }
    }

    void Application::UpdatePhysics(void) {
        physarum_.UsePhysicsProgram();

        glDispatchCompute((NUM_ENTITIES + 255) / 256, 1, 1);
        glMemoryBarrier(GL_SHADER_STORAGE_BARRIER_BIT | GL_VERTEX_ATTRIB_ARRAY_BARRIER_BIT);
    }

    void Application::UpdateGraphics(void) {
        physarum_.UseGraphicsProgram();

        if (window_.IsDirty()) {
            physarum_.SetSimulationArea(
                glm::vec2{window_.FrameBufferWidth(),
                          window_.FrameBufferHeight()});
            window_.SetDirty(false);
        }

        glPointSize(5.0f);
        glDrawArrays(GL_POINTS, 0, NUM_ENTITIES);
    }
}