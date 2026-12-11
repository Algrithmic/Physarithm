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
        float angle_;

        Agent();
        Agent(glm::vec3 position, float angle);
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
        Physarum(std::uint32_t n, glm::vec2 area);
        ~Physarum();

        Physarum(Physarum const &) = delete;

        void UseGraphicsProgram(void);
        void UsePhysicsProgram(void);

        void SetSimulationArea(glm::vec2 area);
        void SetDeltaTime(float delta_time);
    private:
        void InitGraphics_(glm::vec2 area);
        void InitPhysics_(glm::vec2 area);
    };
}

#endif