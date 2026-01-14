#pragma once

#include <ECS/Registry.h>

struct GLFWwindow;

namespace Systems {
    class AnimationSystem {
    public:
        AnimationSystem() = default;
        ~AnimationSystem() = default;

        void update(ECS::Registry& registry, float dt, GLFWwindow* window);
    };
}
