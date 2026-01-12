#pragma once

#include <ECS/Registry.h>
#include <Core/AssetManager.h>
#include <Components/Components.h>

namespace Prefabs {
    inline ECS::Entity CreatePlayer(ECS::Registry& registry, Core::AssetManager& assets, float x, float y) {
        ECS::Entity player = registry.CreateEntity();
        registry.addComponent<Components::Transform>(player, { .position = {x, y} });
        registry.addComponent<Components::Sprite>(player, {});
        registry.addComponent<Components::PlayerInput>(player, {});
        registry.addComponent<Components::Animation>(player, Components::Animation{
            .currentDirection = Components::direction::Right,
            .stateTextures = {
                {Components::state::Idle, Components::Sprite{
                    .texture = assets.GetTexture("PlayerIdle"),
                    .rows = 3,
                    .columns = 4
                }},
                {Components::state::Walk, Components::Sprite{
                    .texture = assets.GetTexture("PlayerWalk"),
                    .rows = 3,
                    .columns = 6
                }}
            }
        });
        return player;
    }

    inline ECS::Entity CreateTree(ECS::Registry& registry, Core::AssetManager& assets, float x, float y) {
        ECS::Entity tree = registry.CreateEntity();
        registry.addComponent<Components::Transform>(tree, { .position = {x, y} });
        registry.addComponent<Components::Sprite>(tree, Components::Sprite{ 
            .texture = assets.GetTexture("Tree"),
            .rows = 1,
            .columns = 5,
            .currentColumn = 3
        });
        return tree;
    }

    inline ECS::Entity CreateChicken(ECS::Registry& registry, Core::AssetManager& assets, float x, float y) {
        ECS::Entity chicken = registry.CreateEntity();
        registry.addComponent<Components::Transform>(chicken, { .position = {x, y} });
        registry.addComponent<Components::Sprite>(chicken, {});
        registry.addComponent<Components::Animation>(chicken, Components::Animation{
            .currentDirection = Components::direction::Up,
            .stateTextures = {
                {Components::state::Idle, Components::Sprite{
                    .texture = assets.GetTexture("Chicken"),
                    .rows = 2,
                    .columns = 4
                }},
            }
        });
        return chicken;
    }
}