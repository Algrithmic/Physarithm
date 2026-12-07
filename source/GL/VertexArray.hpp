#ifndef GL_VERTEX_ARRAY_HPP
#define GL_VERTEX_ARRAY_HPP

#include "GL/VertexBuffer.hpp"

namespace GL {
    class VertexArray {
    private:
        GLuint vao_ = 0;
    public:
        VertexArray();
        ~VertexArray();

        VertexArray(VertexArray const &) = delete;  // Copy constructor

        void Bind(void);
        void SetAttribute(VertexBuffer &vbo,
                          GLuint location,
                          GLint components,
                          GLsizei stride,
                          std::size_t offset,
                          GLuint divisor = 0);
        GLuint Id(void) { return vao_; }
    };
}

#endif