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
    private:
        GLuint id_;

    public:
        explicit Buffer(void);                      // Constructor
        Buffer(Buffer const &)            = delete; // Copy constructor
        Buffer &operator=(Buffer const &) = delete; // Copy assignment 

        ~Buffer(void);                              // Destructor 
        
        void Bind(GLenum target) const noexcept;
        void BindBase(GLenum target, GLuint index) const noexcept;
        void Upload(GLenum target,
                    void const *data,
                    std::size_t bytes,
                    GLenum usage) const noexcept;
        void Update(GLenum target,
                    void const *data,
                    std::size_t bytes,
                    std::size_t offset = 0) const noexcept;
        GLuint Id(void) const noexcept { return id_; }
    };
}

#endif