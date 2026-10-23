
extern "C" {
    #include "glad/glad.h"
}

#include "GL/VertexArray.hpp"

namespace GL {
    // VertexArray Class definitions
    VertexArray::VertexArray() { 
        glGenVertexArrays(1, &m_vao);
    }
    VertexArray::~VertexArray() { 
        glDeleteVertexArrays(1, &m_vao); 
    }

    void VertexArray::bind(void) { 
        glBindVertexArray(m_vao);
    }
    
    void VertexArray::setAttribute(VertexBuffer &vbo, GLuint location, 
                                   GLint components, GLsizei stride, 
                                   std::size_t offset, GLuint divisor) {
        bind();
        vbo.bind();
        glVertexAttribPointer(location, components, GL_FLOAT, GL_FALSE, stride, 
                              reinterpret_cast<void *>(offset));
        glEnableVertexAttribArray(location);
        glVertexAttribDivisor(location, divisor);
    }
}