#include <cstddef>

extern "C" {
    #include "glad/glad.h"
}

#include "GL/Buffer.hpp"

namespace GL
{
    Buffer::Buffer(GLenum target) : 
        m_target(target) 
    { 
        glGenBuffers(1, &m_id); 
    }

    Buffer::~Buffer() { 
        glDeleteBuffers(1, &m_id); 
    }
    
    void Buffer::bind(void) const noexcept { 
        glBindBuffer(m_target, m_id); 
    }

    void Buffer::upload(void const *data, std::size_t bytes, GLenum usage) const noexcept {
        bind();
        glBufferData(m_target, bytes, data, usage); 
    }

    void Buffer::update(void const *data, std::size_t bytes, std::size_t offset) const noexcept {
        bind();
        glBufferSubData(m_target, offset, bytes, data);
    }
}
