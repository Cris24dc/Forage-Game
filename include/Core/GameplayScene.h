#pragma once

#include <vector>
#include <Core/Scene.h>
#include <Core/Prefabs.h>

namespace Core {
    class GameplayScene : public Core::Scene {
    private:
        std::vector<ECS::Entity> m_entities;
    public:
        void Load(ECS::Registry& registry, Core::AssetManager& assets) override {
            m_entities.reserve(3);
            m_entities.push_back(Prefabs::CreatePlayer(registry, assets, 100.0f, 100.0f));
            m_entities.push_back(Prefabs::CreateTree(registry, assets, 500.0f, 500.0f));
            m_entities.push_back(Prefabs::CreateChicken(registry, assets, 500.0f, 100.0f));
        }

        void Unload(ECS::Registry& registry) override {
            for (auto entity : m_entities) {
                registry.DestroyEntity(entity);
            }
            m_entities.clear();
        }
    };
}
