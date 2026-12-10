#ifndef SIMULATION_PHYSARUM_HPP
#define SIMULATION_PHYSARUM_HPP

#include <vector>

#include "glm/glm.hpp"

#include "GL/Program.hpp"
#include "GL/VertexArray.hpp"
#include "GL/Buffer.hpp"


namespace Simulation {
    struct Agent {
        glm::vec3 position_;
        std::uint32_t angle_;

        Agent();
        Agent(glm::vec3 position, std::uint32_t angle);
    };

    struct GraphicsMesh {
        GL::Program program_;
        GL::VertexArray vao_;
    };

    struct PhysicsMesh {
        GL::Program program_;
    };

    class Physarum {
    private:
        std::uint32_t num_agents_;
        std::vector<Agent> agents_;
        GL::Buffer buffer_;
        GraphicsMesh graphics_mesh_;
        PhysicsMesh physics_mesh_;
    public:
        Physarum(std::uint32_t n, std::int32_t fb_width, std::int32_t fb_height);
        ~Physarum();

        Physarum(Physarum const &) = delete;

        void UseGraphicsProgram(void);
        void UsePhysicsProgram(void);
    private:
        void InitGraphics_(float area_width, float area_height);
        void InitPhysics_(std::uint32_t area_width, std::uint32_t area_height);
    };
}

#endif