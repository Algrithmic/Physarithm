#include <cstddef>

extern "C" {
    #include "glad/glad.h"
}

#include "GL/Buffer.hpp"

namespace GL {
    Buffer::Buffer(GLenum target) :
        target_(target) {
        glGenBuffers(1, &id_);
    }

    Buffer::~Buffer() {
        glDeleteBuffers(1, &id_);
    }

    void Buffer::Bind(void) const noexcept {
        glBindBuffer(target_, id_);
    }

    void Buffer::Upload(void const *data, std::size_t bytes, GLenum usage) const noexcept {
        Bind();
        glBufferData(target_, bytes, data, usage);
    }

    void Buffer::Update(void const *data, std::size_t bytes, std::size_t offset) const noexcept {
        Bind();
        glBufferSubData(target_, offset, bytes, data);
    }
}
