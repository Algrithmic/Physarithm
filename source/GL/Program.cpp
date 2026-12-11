#include <iostream>
#include <stdexcept>
#include <cstdint>
#include <string>

extern "C" {
    #include "glad/glad.h"
}

#include "GL/Program.hpp"
#include "GL/Shader.hpp"

namespace {
    std::int32_t programCompilationStatus(GLuint program) {
        using namespace std;
        
        constexpr size_t msg_size = 512;
        int32_t success = 0;
        string info_log(msg_size, '\0');

        glGetProgramiv(program, GL_LINK_STATUS, &success);
        if (!success) {
            glGetProgramInfoLog(program, msg_size, nullptr, info_log.data());
            cerr << "ERROR : SHADER PROGRAM - Linking Failure\n";
            cerr << info_log.c_str() << '\n';
        }
        return success;
    }
}

namespace GL {
    Program::Program(Shader const &vertex, Shader const &fragment) {
        progid_ = glCreateProgram();

        // Successful compilation
        glAttachShader(progid_, vertex.ShaderId());
        glAttachShader(progid_, fragment.ShaderId());

        // Link
        glLinkProgram(progid_);

        if (!programCompilationStatus(progid_)) {
            glDeleteProgram(progid_);
            throw std::runtime_error("Shader Program Compilation Failure");
        }
    }

    Program::Program(Shader const &compute) {
        progid_ = glCreateProgram();

        // Successful compilation
        glAttachShader(progid_, compute.ShaderId());

        // Link
        glLinkProgram(progid_);

        if (!programCompilationStatus(progid_)) {
            glDeleteProgram(progid_);
            throw std::runtime_error("Shader Program Compilation Failure");
        }
    }

    Program::~Program() {
        glDeleteProgram(progid_);
    }

    GLsizei Program::GetUniformLocation(GLchar const *name) {
        return glGetUniformLocation(progid_, name);
    }

    void Program::SetUniform1f(GLint location, GLfloat const value) {
        glUniform1f(location, value);
    }

    void Program::SetUniform1ui(GLint location, GLuint const value) {
        glUniform1ui(location, value);
    }

    void Program::SetUniform1i(GLint location, GLint const value) {
        glUniform1i(location, value);
    }

    void Program::SetUniformMatrix4(GLint location, GLsizei count, GLboolean transpose, GLfloat const *value) {
        glUniformMatrix4fv(location, count, transpose, value);
    }

    void Program::Use(void) const {
        glUseProgram(progid_);
    }
}