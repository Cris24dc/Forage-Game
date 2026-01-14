#pragma once

#include <Core/Timer.h>
#include <Core/AssetManager.h>
#include <Core/Scene.h>
#include <Graphics/Window.h>
#include <ECS/Registry.h>

// Forward declarations
namespace Systems {
    class RenderSystem;
    class MovementSystem;
    class AnimationSystem;
    class ParticleSystem;
    class CollisionSystem;
}

#include <memory>
#include <string>

namespace Core {
    class Game {
    private:
        std::unique_ptr<Timer> _timer;
        std::unique_ptr<Graphics::Window> _window;
        std::unique_ptr<ECS::Registry> _registry;
        std::unique_ptr<Systems::RenderSystem> _renderSystem;
        std::unique_ptr<Systems::MovementSystem> _movementSystem;
        std::unique_ptr<Systems::AnimationSystem> _animationSystem;
        std::unique_ptr<Systems::ParticleSystem> _particleSystem;
        std::unique_ptr<Systems::CollisionSystem> _collisionSystem;
        std::unique_ptr<Core::AssetManager> _assetManager;
        std::unique_ptr<Core::Scene> _currentScene;
        
        void LoadAssets();
        void LoadInitialScene();

    public:
        Game(std::string name, int width, int height);
        ~Game();

        void Run();
    };
}
