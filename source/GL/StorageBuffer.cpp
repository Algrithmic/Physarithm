#include <cstdint>

extern "C" {
    #include "glad/glad.h"
}

#include "GL/StorageBuffer.hpp"

namespace GL
{
    StorageBuffer::StorageBuffer() : 
        Buffer(GL_SHADER_STORAGE_BUFFER) 
    { 
        // Constructor 
    }
    
    void StorageBuffer::bindBase(GLuint index) const noexcept {
        bind();
        glBindBufferBase(GL_SHADER_STORAGE_BUFFER, index, m_id);
    }
}