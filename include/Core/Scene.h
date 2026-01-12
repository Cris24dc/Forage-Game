#pragma once

#include <ECS/Registry.h>
#include <Core/AssetManager.h>

namespace Core{
    class Scene {
    public:
        virtual ~Scene() = default;

        virtual void Load(ECS::Registry& registry, Core::AssetManager& assets) = 0;
        virtual void Unload(ECS::Registry& registry) = 0;
    };
}
