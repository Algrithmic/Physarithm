#include <iostream>

extern "C" {
    #include "glad/glad.h"
}

#include "GL/VertexBuffer.hpp"

namespace GL {
    // VertexBuffer Class definitions
    VertexBuffer::VertexBuffer() : Buffer(GL_ARRAY_BUFFER)  
    {   
        // Constructor
    }
}