
extern "C" {
    #include "glad/glad.h"
}

#include "GL/VertexArray.hpp"

namespace GL {
    // VertexArray class definitions
    VertexArray::VertexArray() {
        glGenVertexArrays(1, &vao_);
    }
    VertexArray::~VertexArray() {
        glDeleteVertexArrays(1, &vao_);
    }

    void VertexArray::Bind(void) const noexcept {
        glBindVertexArray(vao_);
    }

    void VertexArray::SetAttribute(Buffer &buffer, GLuint location,
                                   GLint components, GLsizei stride,
                                   std::size_t offset, GLuint divisor) const noexcept {
        Bind();
        buffer.Bind(GL_ARRAY_BUFFER);
        glVertexAttribPointer(location, components, GL_FLOAT, GL_FALSE, stride,
                              reinterpret_cast<void *>(offset));
        glEnableVertexAttribArray(location);
        glVertexAttribDivisor(location, divisor);
    }
}