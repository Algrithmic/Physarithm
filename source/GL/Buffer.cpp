#include <cstddef>

extern "C" {
    #include "glad/glad.h"
}

#include "GL/Buffer.hpp"

namespace GL {
    Buffer::Buffer(void) {
        glGenBuffers(1, &id_);
    }

    Buffer::~Buffer(void) {
        glDeleteBuffers(1, &id_);
    }

    void Buffer::Bind(GLenum target) const noexcept {
        glBindBuffer(target, id_);
    }

    void Buffer::BindBase(GLenum target, GLuint index) const noexcept {
        if (target == GL_SHADER_STORAGE_BUFFER) {
            glBindBuffer(target, id_);
            glBindBufferBase(target, index, id_);
        }
    }

    void Buffer::Upload(GLenum target, 
                        void const *data, 
                        std::size_t bytes, 
                        GLenum usage) const noexcept {
        glBindBuffer(target, id_);
        glBufferData(target, bytes, data, usage);
    }

    void Buffer::Update(GLenum target, 
                        void const *data, 
                        std::size_t bytes, 
                        std::size_t offset) const noexcept {
        glBindBuffer(target, id_);
        glBufferSubData(target, offset, bytes, data);
    }
}
