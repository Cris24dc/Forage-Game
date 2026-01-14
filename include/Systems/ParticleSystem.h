#pragma once

#include <ECS/Registry.h>
#include <Core/AssetManager.h>

#include <GLFW/glfw3.h>

namespace Systems {
    class ParticleSystem {
    private:
        float _cooldown;
        float _fireRate;
        
    public:
        ParticleSystem();
        ~ParticleSystem();

        void update(ECS::Registry& registry, float dt, GLFWwindow* window, Core::AssetManager& assets);
    };
}
