#include <iostream>
#include <random>

#include "glm/glm.hpp"
#include "glm/gtc/matrix_transform.hpp"
#include "glm/gtc/type_ptr.hpp"
extern "C" {
    #include "glad/glad.h"
}

#include "Simulation/Physarum.hpp"

#include "GL/Shader.hpp"


namespace Simulation {
    Agent::Agent() :
        position_(0.0f, 0.0f, 0.0f),
        angle_(rand() % 360) {}

    Agent::Agent(glm::vec3 position, std::uint32_t angle) :
        position_(position),
        angle_(angle) {}

    Physarum::Physarum(
        std::uint32_t n,
        glm::vec2 area) : 
            simulation_area_(area),
            num_agents_(n),
            buffer_(),
            graphics_mesh_{
                GL::Program(GL::Shader("assets/shaders/agent.vert"),
                            GL::Shader("assets/shaders/agent.frag")),
                GL::VertexArray()
            },
            physics_mesh_{
                GL::Program(GL::Shader("assets/shaders/agent.comp")),
            }
    {
        for (std::size_t i = 0; i < n; i++) {
            agents_.emplace_back(Agent());
        }
        InitGraphics_();
        InitPhysics_();
    }

    Physarum::~Physarum() {

    }

    void Physarum::UseGraphicsProgram(void) {
        graphics_mesh_.program_.Use();
        graphics_mesh_.vao_.Bind();
    }

    void Physarum::UsePhysicsProgram(void) {
        physics_mesh_.program_.Use();
    }

    void Physarum::InitGraphics_(void) {
        buffer_.Bind(GL_ARRAY_BUFFER);
        graphics_mesh_.vao_.Bind();

        buffer_.Upload(
            GL_ARRAY_BUFFER,
            agents_.data(),
            agents_.size() * sizeof(Agent),
            GL_STATIC_DRAW);

        graphics_mesh_.vao_.SetAttribute(buffer_, 0, 2, sizeof(Agent), 0);
        graphics_mesh_.program_.Use();
        
        float halfwidth  = simulation_area_.x  / 2;
        float halfheight = simulation_area_.y / 2;
        glm::mat4 projection = glm::ortho(
            -halfwidth,  halfwidth,     // left,   right
            -halfheight, halfheight,    // bottom, top
            -1.0f,       1.0f           // near,   far
        );

        graphics_mesh_.program_.SetUniformMatrix4(
            graphics_mesh_.program_.GetUniformLocation("projection"), 
            1, 
            GL_FALSE, 
            glm::value_ptr(projection));
    }

    void Physarum::InitPhysics_(void) {
        buffer_.Bind(GL_SHADER_STORAGE_BUFFER);
        
        buffer_.Upload(
            GL_SHADER_STORAGE_BUFFER,
            agents_.data(),
            agents_.size() * sizeof(Agent),
            GL_STATIC_DRAW);
        
        buffer_.BindBase(GL_SHADER_STORAGE_BUFFER, 0);
        physics_mesh_.program_.Use();

        physics_mesh_.program_.SetUniform1ui(
            physics_mesh_.program_.GetUniformLocation("num_agents"), 
            agents_.size());
        physics_mesh_.program_.SetUniform1ui(
            physics_mesh_.program_.GetUniformLocation("frame_width"), 
            static_cast<std::uint32_t>(simulation_area_.x));
        physics_mesh_.program_.SetUniform1ui(
            physics_mesh_.program_.GetUniformLocation("frame_height"), 
            static_cast<std::uint32_t>(simulation_area_.y));
    }

    void Physarum::SetSimulationArea(glm::vec2 area) {
        simulation_area_ = area;

        float halfwidth  = simulation_area_.x / 2;
        float halfheight = simulation_area_.y / 2;
        glm::mat4 projection = glm::ortho(
            -halfwidth,  halfwidth,     // left,   right
            -halfheight, halfheight,    // bottom, top
            -1.0f,       1.0f           // near,   far
        );

        graphics_mesh_.program_.SetUniformMatrix4(
            graphics_mesh_.program_.GetUniformLocation("projection"), 
            1, 
            GL_FALSE, 
            glm::value_ptr(projection));
    }
}