#ifndef GL_BUFFER_HPP
#define GL_BUFFER_HPP

#include <cstddef>

namespace GL {
    // Forward declarations
    // (C-style data types used to stay consistent with the GLAD API)
    typedef unsigned int GLenum;
    typedef unsigned int GLuint;
    typedef          int GLint;
    typedef          int GLsizei;

    class Buffer {
    protected:
        GLuint id_ = 0;
        GLenum target_;
        explicit Buffer(GLenum target); // Constructor
        ~Buffer();                      // Destructor
    public:
        Buffer(Buffer const &)            = delete; // Copy constructor
        Buffer &operator=(Buffer const &) = delete; // Copy assignment
        
        void Bind(void) const noexcept;
        void Upload(void const *data, 
                    std::size_t bytes,
                    GLenum usage) const noexcept;
        void Update(void const *data,
                    std::size_t bytes,
                    std::size_t offset = 0) const noexcept;
        GLuint Id(void) const noexcept { return id_; }
    };
}

#endif