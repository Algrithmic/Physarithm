#ifndef CORE_CALLBACKS_HPP
#define CORE_CALLBACKS_HPP

#include <cstdint>
#include <string>

typedef struct GLFWwindow GLFWwindow;

namespace Core {
    void ErrorCallback(std::int32_t, char const *);                        
    void FrameBufferSizeCallback(GLFWwindow *, std::int32_t, std::int32_t);
    void WindowSizeCallback(GLFWwindow *, std::int32_t, std::int32_t);
}
    
#endif