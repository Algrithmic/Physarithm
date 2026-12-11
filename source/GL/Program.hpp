#ifndef GL_PROGRAM_HPP
#define GL_PROGRAM_HPP

#include <cstdint>

namespace GL {
    // Forward declarations
    class Shader;
    typedef unsigned  int GLuint;
    typedef           int GLint;
    typedef           int GLsizei;
    typedef          char GLchar;
    typedef unsigned char GLboolean;
    typedef         float GLfloat;
    
    class Program {
    private:
        GLuint progid_;

    public:
        // Constructor reads and builds the shader
        Program(Shader const &vertex, Shader const &fragment);
        explicit Program(Shader const &compute);
        ~Program(); // Destructor

        Program(Program const &)            = delete;
        Program &operator=(Program const &) = delete;

        GLsizei GetUniformLocation(GLchar const *name);
        void SetUniform1f(GLint location, GLfloat const value);
        void SetUniform1i(GLint location, GLint const value);
        void SetUniform1ui(GLint location, GLuint const value);
        void SetUniformMatrix4(GLint location,
                               GLsizei count,
                               GLboolean transpose,
                               GLfloat const *value);

        void Use(void) const;
        GLuint Id(void) const { return progid_; }
    };
}


#endif