#pragma once

#include <ECS/Registry.h>

namespace Systems {
    class AnimationSystem {
    private:
        
    public:
        AnimationSystem() = default;
        ~AnimationSystem() = default;

        void update(ECS::Registry& registry, float dt);
    };
}