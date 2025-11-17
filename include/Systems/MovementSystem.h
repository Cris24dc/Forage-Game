#pragma once

#include <ECS/Registry.h>

struct GLFWwindow;

namespace Systems {
    class MovementSystem {
    private:
        
    public:
        MovementSystem() = default;
        ~MovementSystem() = default;

        void update(ECS::Registry& registry, float dt, GLFWwindow* window);
    };
}