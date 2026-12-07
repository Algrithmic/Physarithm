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
        position_(0.0f, 0.0f),
        angle_(rand() % 360) {}

    Agent::Agent(glm::vec2 position, std::uint16_t angle) :
        position_(position),
        angle_(angle) {}

    Physarum::Physarum(
        std::uint32_t n, 
        std::int32_t fb_width, 
        std::int32_t fb_height) :
            num_agents_(n),
            agent_mesh_{
                GL::Program(GL::Shader("assets/shaders/agent.vert"),
                            GL::Shader("assets/shaders/agent.frag")),
                GL::VertexBuffer(),
                GL::VertexArray()
    } {
        for (std::size_t i = 0; i < n; i++) {
            agents_.emplace_back(Agent());
        }

        InitAgentMesh_();

        float half_width  = static_cast<float>(fb_width);
        float half_height = static_cast<float>(fb_height);
        glm::mat4 projection = glm::ortho(
            -half_width,  half_width,   // left,   right
            -half_height, half_height,  // bottom, top
            -1.0f,        1.0f          // near,   far
        );

        GLint loc = agent_mesh_.program_.GetUniformLocation("projection");
        agent_mesh_.program_.SetUniformMatrix4(loc, 1, GL_FALSE, glm::value_ptr(projection));
    }

    Physarum::~Physarum() {

    }

    void Physarum::InitAgentMesh_(void) {
        agent_mesh_.vbo_.Bind();
        agent_mesh_.vao_.Bind();

        agent_mesh_.vbo_.Upload(agents_.data(),
                               agents_.size() * sizeof(Agent),
                               GL_STATIC_DRAW);

        GLsizei stride = sizeof(Agent);
        agent_mesh_.vao_.SetAttribute(agent_mesh_.vbo_, 0, 2, stride, 0);

        agent_mesh_.program_.Use();
    }
}