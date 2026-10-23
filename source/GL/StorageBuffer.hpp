#ifndef STORAGE_BUFFER_HPP
#define STORAGE_BUFFER_HPP

#include "GL/Buffer.hpp"

namespace GL {
    class StorageBuffer : public Buffer {
    public:
        StorageBuffer();

        void bindBase(GLuint index) const noexcept;
    };
}

#endif