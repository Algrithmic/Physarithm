#ifndef BUFFER_HPP
#define BUFFER_HPP

#include <cstddef>

namespace GL {
    // forward declarations 
    // (C-Style Data Types used to stay consistent with GLAD API)
    typedef unsigned int GLenum;
    typedef unsigned int GLuint;
    typedef          int GLint;
    typedef          int GLsizei;

    class Buffer {
    protected:
        GLuint m_id = 0;
        GLenum m_target;
        explicit Buffer(GLenum target); // Constructor
        ~Buffer();                      // Destructor
    public:
        Buffer(Buffer const &)            = delete; // Copy Constructor
        Buffer &operator=(Buffer const &) = delete; // Copy Assignment

        void bind(void) const noexcept;
        void upload(void const *data, 
            std::size_t bytes, 
            GLenum usage) const noexcept;
        void update(void const *data, 
                    std::size_t bytes, 
                    std::size_t offset = 0) const noexcept;
        GLuint id(void) const noexcept { return m_id; }
    };
}

#endif