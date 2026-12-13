#ifndef CORE_APPLICATION_HPP
#define CORE_APPLICATION_HPP

#include <cstdint>

#include "Core/Window.hpp"
#include "Simulation/Physarum.hpp"


namespace Core {
    enum class State {
        UNINITIALIZED = 0,
        INITIALIZED,
        RUNNING,
        PAUSED
    };

    class Application {
    private:
        State      state_;
        Window     window_;
        Simulation::Physarum physarum_;
        
    public:
        Application();
        void Run(void);

        State GetState(void) const  { return state_;  }
        void  SetState(State state) { state_ = state; }

        void UpdatePhysics(void);
        void UpdateGraphics(void);
        void UpdateSettings(void);
    };
}
#endif