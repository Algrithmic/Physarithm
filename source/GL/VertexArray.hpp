#ifndef GL_VERTEX_ARRAY_HPP
#define GL_VERTEX_ARRAY_HPP

#include "GL/Buffer.hpp"

namespace GL {
    class VertexArray {
    private:
        GLuint vao_ = 0;
    public:
        VertexArray();
        ~VertexArray();

        VertexArray(VertexArray const &) = delete;  // Copy constructor

        void Bind(void) const noexcept;
        void SetAttribute(Buffer &buffer,
                          GLuint location,
                          GLint components,
                          GLsizei stride,
                          std::size_t offset,
                          GLuint divisor = 0) const noexcept;
        GLuint Id(void) { return vao_; }
    };
}

#endif