#include <Systems/ParticleSystem.h>
#include <Components/Components.h>

#include <glm/gtx/vector_angle.hpp>
#include <iostream>

namespace Systems {
    ParticleSystem::ParticleSystem() : _cooldown(0.0f), _fireRate(0.05f) {}
    ParticleSystem::~ParticleSystem() {}

    void ParticleSystem::update(ECS::Registry& registry, float dt, GLFWwindow* window, Core::AssetManager& assets) {
        if (_cooldown > 0.0f) {
            _cooldown -= dt;
        }

        if (glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_LEFT) == GLFW_PRESS && _cooldown <= 0.0f) {
            
            ECS::Entity playerEntity = ECS::MaxEntities;
            Components::Transform playerTransform;
            bool foundPlayer = false;

            for (ECS::Entity e = 0; e < ECS::MaxEntities; e++) {
                if (registry.hasComponent<Components::PlayerInput>(e) && registry.hasComponent<Components::Transform>(e)) {
                    playerTransform = registry.getComponent<Components::Transform>(e);
                    playerEntity = e;
                    foundPlayer = true;
                    break;
                }
            }

            if (foundPlayer) {
                _cooldown = _fireRate;

                int particleCount = 8; 

                for (int i = 0; i < particleCount; i++) {
                    ECS::Entity particle = registry.CreateEntity();
                    
                    float angleRad = glm::radians(playerTransform.rotation.y);
                    glm::vec3 forwardDir;
                    forwardDir.x = sin(angleRad);
                    forwardDir.y = 0.0f;
                    forwardDir.z = cos(angleRad);
                    forwardDir = glm::normalize(forwardDir);

                    glm::vec3 spawnPos = playerTransform.position + glm::vec3(0.0f, 3.0f, 0.0f) + (forwardDir * 1.5f);
                    
                    float spreadFactor = 0.8f; 
                    float spreadX = ((rand() % 100) / 100.0f - 0.5f) * spreadFactor;
                    float spreadY = ((rand() % 100) / 100.0f - 0.5f) * spreadFactor;
                    float spreadZ = ((rand() % 100) / 100.0f - 0.5f) * spreadFactor;

                    float randomScale = 0.02f + ((rand() % 100) / 100.0f) * 0.04f;

                    registry.addComponent(particle, Components::Transform{
                        spawnPos + glm::vec3(spreadX * 0.5f, spreadY * 0.5f, spreadZ * 0.5f),
                        glm::vec3(rand() % 360, rand() % 360, rand() % 360),
                        glm::vec3(randomScale)
                    });

                    Components::MeshRenderer mr;
                    mr.mesh = assets.GetMesh("PlaneMesh"); 
                    
                    mr.useTexture = false; 
                    mr.color = glm::vec3(1.0f, 1.0f, 1.0f);
                    mr.shininess = 32.0f;
                    mr.specularStrength = 0.5f;
                    
                    registry.addComponent(particle, mr);

                    glm::vec3 particleDir = forwardDir + glm::vec3(spreadX, spreadY, spreadZ) * 0.2f;
                    
                    float speed = 45.0f + ((rand() % 20) - 10.0f); 

                    registry.addComponent(particle, Components::Projectile{
                        glm::normalize(particleDir) * speed, 
                        0.5f
                    });
                }
            }
        }

        std::vector<ECS::Entity> toDestroy;
        for (ECS::Entity e = 0; e < ECS::MaxEntities; e++) {
            if (registry.hasComponent<Components::Projectile>(e) && registry.hasComponent<Components::Transform>(e)) {
                auto& proj = registry.getComponent<Components::Projectile>(e);
                auto& trans = registry.getComponent<Components::Transform>(e);

                trans.position += proj.velocity * dt;

                proj.lifetime -= dt;
                if (proj.lifetime <= 0.0f) {
                    toDestroy.push_back(e);
                }
            }
        }

        for (auto e : toDestroy) {
            registry.DestroyEntity(e);
        }
    }
}
