#include <iostream>
#include <cstdint>

extern "C" {
    #include "glfw3.h"
}

#include "Core/Window.hpp"
#include "Core/Callbacks.hpp"
#include "Simulation/Physarum.hpp"

namespace Core {
    void ErrorCallback(std::int32_t code, char const *description) { 
        std::cerr << "GLFW error 0x" << std::hex << code << ": " << description << '\n'; 
    }

    void FrameBufferSizeCallback(GLFWwindow *window, std::int32_t fb_width, std::int32_t fb_height) {
        Window *self = static_cast<Window *>(glfwGetWindowUserPointer(window));
        if (self == nullptr) {
            std::cerr << "ERROR: Unable to resize window frame buffer.\n";
            return;
        }

        self->framebuf_width_  = fb_width;
        self->framebuf_height_ = fb_height;
        glViewport(0, 0, fb_width, fb_height);

        self->SetDirty(true);
    }

    void WindowSizeCallback(GLFWwindow *window, std::int32_t width, std::int32_t height) {
        Window *self = static_cast<Window *>(glfwGetWindowUserPointer(window));
        if (self == nullptr) {
            std::cerr << "ERROR: Unable to resize window.\n";
            return;
        }

        self->width_  = width;
        self->height_ = height;

        self->SetDirty(true);
    }
}