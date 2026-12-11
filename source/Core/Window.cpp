#include <iostream>
#include <stdexcept>

extern "C" {
    #include "glad/glad.h"
    #include "glfw3.h"
}

#include "Core/Window.hpp"


namespace Core {
    Window::Window(std::string const title, std::int32_t width, std::int32_t height) :
        width_(width),
        height_(height) {
        glfwSetErrorCallback(ErrorCallback);

        // Init window
        if (glfwInit() == GLFW_FALSE)
            throw std::runtime_error("Unable to initialize GLFW");
        
        glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
        glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
        glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
        glfwWindowHint(GLFW_RESIZABLE, GLFW_TRUE);

        handle_ = glfwCreateWindow(width, height, title.c_str(), nullptr, nullptr);
        if (handle_ == nullptr) {
            glfwTerminate();
            throw std::runtime_error("Unable to create GLFW window");
        }
        
        glfwMakeContextCurrent(handle_);

        // Init GLAD (OpenGL)
        if (!gladLoadGLLoader(reinterpret_cast<GLADloadproc>(glfwGetProcAddress))) {
            glfwDestroyWindow(handle_);
            glfwTerminate();
            throw std::runtime_error("Unable to load GL loader");
        }

        // Window setup
        glfwSetWindowUserPointer(handle_, this);
        glfwGetFramebufferSize(handle_, &framebuf_width_, &framebuf_height_);

        // Window callbacks
        glfwSetFramebufferSizeCallback(handle_, FrameBufferSizeCallback);
        glfwSetWindowSizeCallback(handle_, WindowSizeCallback);

        last_time_ = glfwGetTimerValue();
    }

    Window::~Window(void) {
        if (handle_ != nullptr)
            glfwDestroyWindow(handle_);
        glfwTerminate();
    }

    float Window::GetDeltaTime(void) {
        std::uint64_t const now = glfwGetTimerValue();
        float elapsed = static_cast<float>(now - last_time_) / static_cast<float>(glfwGetTimerFrequency());
        last_time_ = now;

        return elapsed;
    }
}