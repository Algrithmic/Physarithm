#ifndef SIMULATION_PHYSARUM_HPP
#define SIMULATION_PHYSARUM_HPP

#include <vector>

#include "glm/glm.hpp"

#include "GL/Program.hpp"
#include "GL/VertexArray.hpp"
#include "GL/VertexBuffer.hpp"


namespace Simulation {
    struct Agent {
        glm::vec2 position_;
        std::uint16_t angle_;

        Agent();
        Agent(glm::vec2 position, std::uint16_t angle);
    };

    struct Mesh {
        GL::Program program_;
        GL::VertexBuffer vbo_;
        GL::VertexArray vao_;
    };

    class Physarum {
    private:
        std::uint32_t num_agents_;
        std::vector<Agent> agents_;
        Mesh agent_mesh_;

        void InitAgentMesh_(void);
    public:
        Physarum(std::uint32_t n, std::int32_t fb_width, std::int32_t fb_height);
        ~Physarum();

        Physarum(Physarum const &) = delete;
    };
}

#endif