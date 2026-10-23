#ifndef VERTEX_ARRAY_HPP
#define VERTEX_ARRAY_HPP

#include "GL/VertexBuffer.hpp"

namespace GL {
    class VertexArray {
    private:
        GLuint m_vao = 0;
    public:
        VertexArray();
        ~VertexArray();

        VertexArray(VertexArray const &) = delete;  // Copy Constructor

        void bind(void);
        void setAttribute(VertexBuffer &vbo,  
                          GLuint location,    
                          GLint components,   
                          GLsizei stride,     
                          std::size_t offset, 
                          GLuint divisor = 0);
        GLuint id(void) { return m_vao; }
    };
}

#endif