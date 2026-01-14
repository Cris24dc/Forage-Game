#pragma once

#include <Core/Scene.h>
#include <Components/Components.h>
#include <Graphics/Mesh.h>

#include <vector>
#include <memory>

namespace Core {
    struct BuildingData {
        glm::vec3 position;
        float rotationY;
    };

    class GameplayScene : public Core::Scene {
    private:
        std::vector<ECS::Entity> m_entities;
        
    public:
        void Load(ECS::Registry& registry, Core::AssetManager& assets) override {
            
            ECS::Entity camera = registry.CreateEntity();
            glm::vec3 camPos(0.0f, 35.0f, 35.0f);
            
            registry.addComponent(camera, Components::Transform{
                camPos, 
                glm::vec3(0.0f, 0.0f, 0.0f),
                glm::vec3(1.0f)
            });

            Components::Camera camComp;
            camComp.fov = 60.0f;
            camComp.front = glm::normalize(glm::vec3(0.0f, -0.5f, -1.0f)); 
            camComp.up = glm::vec3(0.0f, 1.0f, 0.0f);
            
            registry.addComponent(camera, camComp);
            m_entities.push_back(camera);

            auto planeMesh = assets.GetMesh("PlaneMesh");
            auto groundTex = assets.GetTexture("GroundTex");
            auto groundNormal = assets.GetTexture("AsphaltNormal");

            ECS::Entity ground = registry.CreateEntity();
            registry.addComponent(ground, Components::Transform{
                glm::vec3(0.0f, 0.0f, 0.0f),
                glm::vec3(0.0f, 0.0f, 0.0f),
                glm::vec3(250.0f) 
            });
            
            Components::MeshRenderer groundRenderer;
            groundRenderer.mesh = planeMesh;
            groundRenderer.texture = groundTex;
            groundRenderer.normalMap = groundNormal; 
            groundRenderer.shininess = 16.0f;
            groundRenderer.specularStrength = 0.2f;
            groundRenderer.tiling = glm::vec2(50.0f, 50.0f);

            registry.addComponent(ground, groundRenderer);
            m_entities.push_back(ground);

            auto meshBuilding = assets.GetMesh("BuildingMesh");
            auto buildingTex = assets.GetTexture("BuildingTexture");
            auto buildingNormal = assets.GetTexture("BuildingNormal");

            std::vector<BuildingData> buildings = {
                { glm::vec3(-100.0f, 36.0f, -80.0f), -45.0f },
                { glm::vec3(100.0f, 36.0f, -80.0f), -135.0f },
                { glm::vec3(-82.0f, 36.0f, -125.0f), 0.0f },
                { glm::vec3(82.0f, 36.0f, -125.0f), -180.0f },
                { glm::vec3(-82.0f, 36.0f, -170.0f), 0.0f },
                { glm::vec3(42.0f, 36.0f, -230.0f), -90.0f },
                { glm::vec3(-45.0f, 36.0f, -230.0f), -90.0f },
            };

            for (const auto& b : buildings) {
                ECS::Entity ent = registry.CreateEntity();
                
                registry.addComponent(ent, Components::Transform{
                    b.position,
                    glm::vec3(0.0f, b.rotationY, 0.0f),
                    glm::vec3(5.0f)
                });

                Components::MeshRenderer br;
                br.mesh = meshBuilding;
                br.texture = buildingTex;
                br.normalMap = buildingNormal;
                br.shininess = 16.0f;
                br.specularStrength = 0.2f;
                br.tiling = glm::vec2(1.0f, 1.0f);
                registry.addComponent(ent, br);

                Components::BoxCollider box;
                box.minLocal = meshBuilding->getMinBound();
                box.maxLocal = meshBuilding->getMaxBound();
                box.isStatic = true;
                registry.addComponent(ent, box);

                m_entities.push_back(ent);
            }

            auto meshIdle = assets.GetMesh("SpiderIdle");
            auto meshWalk1 = assets.GetMesh("SpiderWalk1");
            auto meshWalk2 = assets.GetMesh("SpiderWalk2");
            auto meshWalk3 = assets.GetMesh("SpiderWalk3");
            auto meshWalk4 = assets.GetMesh("SpiderWalk4");
            auto meshWalk5 = assets.GetMesh("SpiderWalk5");
            auto meshWalk6 = assets.GetMesh("SpiderWalk6");
            auto playerTex  = assets.GetTexture("SpiderTex");
            auto playerNormal = assets.GetTexture("PlasticNormal");

            ECS::Entity player = registry.CreateEntity();
            registry.addComponent(player, Components::Transform{
                glm::vec3(0.0f, 5.0f, 0.0f), 
                glm::vec3(0.0f, 0.0f, 0.0f),
                glm::vec3(1.0f)
            });
            
            Components::MeshRenderer playerRenderer;
            playerRenderer.mesh = meshIdle;
            playerRenderer.texture = playerTex;
            playerRenderer.normalMap = playerNormal; 
            playerRenderer.shininess = 128.0f; 
            playerRenderer.specularStrength = 0.8f; 
            registry.addComponent(player, playerRenderer);
            
            registry.addComponent(player, Components::PlayerInput{});
            
            Components::BoxCollider playerBox;
            playerBox.minLocal = meshIdle->getMinBound() + glm::vec3(1.0f, 0.0f, 1.0f);
            playerBox.maxLocal = meshIdle->getMaxBound() - glm::vec3(1.0f, 0.0f, 1.0f);
            playerBox.isStatic = false;
            registry.addComponent(player, playerBox);

            Components::Animator anim;
            anim.idleMesh = meshIdle;
            anim.walkFrames.push_back(meshIdle);
            anim.walkFrames.push_back(meshWalk1);
            anim.walkFrames.push_back(meshWalk2);
            anim.walkFrames.push_back(meshWalk3);
            anim.walkFrames.push_back(meshIdle);
            anim.walkFrames.push_back(meshWalk4);
            anim.walkFrames.push_back(meshWalk5);
            anim.walkFrames.push_back(meshWalk6);

            registry.addComponent(player, anim);

            m_entities.push_back(player);

            ECS::Entity light = registry.CreateEntity();
            registry.addComponent(light, Components::Transform{
                glm::vec3(20.0f, 50.0f, 20.0f) 
            });
            registry.addComponent(light, Components::Light{ glm::vec3(1.0f, 0.95f, 0.9f), 1.5f }); 
            m_entities.push_back(light);
        }

        void Unload(ECS::Registry& registry) override {
            for (auto entity : m_entities) {
                registry.DestroyEntity(entity);
            }
            m_entities.clear();
        }
    };
}
