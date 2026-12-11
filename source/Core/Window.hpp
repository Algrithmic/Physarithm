#ifndef CORE_WINDOW_HPP
#define CORE_WINDOW_HPP

#include <cstdint>
#include <string>

#include "Callbacks.hpp"

typedef struct GLFWwindow GLFWwindow;

namespace Core {
    class Window {
    private:
        static constexpr std::int32_t DEFAULT_WIDTH  = 800;
        static constexpr std::int32_t DEFAULT_HEIGHT = 600;

        bool dirty_ = false;
        std::int32_t  width_  = DEFAULT_WIDTH;
        std::int32_t  height_ = DEFAULT_HEIGHT;
        std::int32_t  framebuf_width_  = 0;
        std::int32_t  framebuf_height_ = 0;
        std::uint64_t last_time_ = 0;
        GLFWwindow   *handle_ = nullptr;
    
    public:
        Window(std::string const title, 
            std::int32_t w = DEFAULT_WIDTH, 
            std::int32_t h = DEFAULT_HEIGHT);
        ~Window();
        
        Window(Window const &)            = delete;
        Window &operator=(Window const &) = delete;
        Window(Window &&)                 = delete;
        Window &operator=(Window &&)      = delete;
        
        bool IsDirty(void) const noexcept  { return dirty_;  }
        void SetDirty(bool value) noexcept { dirty_ = value; }

        std::int32_t Width(void)  const noexcept { return width_;  }
        std::int32_t Height(void) const noexcept { return height_; }
        std::int32_t FrameBufferWidth(void)  const noexcept { return framebuf_width_;  }
        std::int32_t FrameBufferHeight(void) const noexcept { return framebuf_height_; }
        GLFWwindow  *Handle(void) const noexcept { return handle_; }

        float GetDeltaTime(void);

    private:
        friend void ErrorCallback(std::int32_t, char const *);
        friend void FrameBufferSizeCallback(GLFWwindow *, std::int32_t, std::int32_t);
        friend void WindowSizeCallback(GLFWwindow *, std::int32_t, std::int32_t);
    };
}
#endif