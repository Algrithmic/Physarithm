#ifndef GL_STORAGE_BUFFER_HPP
#define GL_STORAGE_BUFFER_HPP

#include "GL/Buffer.hpp"

namespace GL {
    class StorageBuffer : public Buffer {
    public:
        StorageBuffer();

        void BindBase(GLuint index) const noexcept;
    };
}

#endif