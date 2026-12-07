#include <cstdint>

extern "C" {
    #include "glad/glad.h"
}

#include "GL/StorageBuffer.hpp"

namespace GL {
    StorageBuffer::StorageBuffer() :
        Buffer(GL_SHADER_STORAGE_BUFFER) {
        // Constructor
    }

    void StorageBuffer::BindBase(GLuint index) const noexcept {
        Bind();
        glBindBufferBase(GL_SHADER_STORAGE_BUFFER, index, id_);
    }
}