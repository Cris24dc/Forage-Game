#include <ECS/Entity.h>
#include <Core/Game.h>
#include <Core/GameplayScene.h>
#include <Components/Components.h>
#include <Graphics/Texture.h>
#include <Graphics/Window.h>
#include <Systems/RenderSystem.h>
#include <Systems/MovementSystem.h>
#include <Systems/AnimationSystem.h> 
#include <Systems/ParticleSystem.h>
#include <Systems/CollisionSystem.h>
#include <GLFW/glfw3.h>

namespace Core {
    Game::Game(std::string name, int width, int height) 
    : _window(std::make_unique<Graphics::Window>(name, width, height)),
      _timer(std::make_unique<Timer>()),
      _registry(std::make_unique<ECS::Registry>()),
      _assetManager(std::make_unique<Core::AssetManager>()),
      _currentScene(nullptr)
    {
        _renderSystem = std::make_unique<Systems::RenderSystem>(width, height);
        _movementSystem = std::make_unique<Systems::MovementSystem>();
        _animationSystem = std::make_unique<Systems::AnimationSystem>(); 
        _particleSystem = std::make_unique<Systems::ParticleSystem>();
        _collisionSystem = std::make_unique<Systems::CollisionSystem>();

        _registry->registerComponent<Components::Transform>();
        _registry->registerComponent<Components::MeshRenderer>();
        _registry->registerComponent<Components::Camera>();
        _registry->registerComponent<Components::Light>();
        _registry->registerComponent<Components::PlayerInput>();
        _registry->registerComponent<Components::Animator>(); 
        _registry->registerComponent<Components::Projectile>();
        _registry->registerComponent<Components::BoxCollider>();

        LoadAssets();
        LoadInitialScene();
    }

    Game::~Game() {}

    void Game::Run() {
        while (!_window->shouldClose()) {
            float dt = _timer->Tick();

            _movementSystem->update(*_registry, dt, _window->getWindow());
            _collisionSystem->update(*_registry);
            _animationSystem->update(*_registry, dt, _window->getWindow()); 
            _particleSystem->update(*_registry, dt, _window->getWindow(), *_assetManager);
            
            int bufferWidth, bufferHeight;
            glfwGetFramebufferSize(_window->getWindow(), &bufferWidth, &bufferHeight);

            _renderSystem->setScreenSize(bufferWidth, bufferHeight);

            _window->clear();
            _renderSystem->draw(*_registry);

            _window->onUpdate();
        }
    }

    void Game::LoadAssets() {
        _assetManager->LoadTexture("SpiderTex", "assets/textures/player_texture.png");
        _assetManager->LoadTexture("PlasticNormal", "assets/textures/plastic_normal.png");
        
        _assetManager->LoadTexture("GroundTex", "assets/textures/asphalt_texture.jpg"); 
        _assetManager->LoadTexture("AsphaltNormal", "assets/textures/asphalt_normal.jpg");

        _assetManager->LoadTexture("BuildingTexture", "assets/textures/building2_texture.jpg");
        _assetManager->LoadTexture("BuildingNormal", "assets/textures/building_normal.png");

        _assetManager->LoadMesh("PlaneMesh", "assets/models/plane.glb");
        _assetManager->LoadMesh("BuildingMesh", "assets/models/building.glb");

        _assetManager->LoadMesh("SpiderIdle", "assets/models/player_idle.glb");
        _assetManager->LoadMesh("SpiderWalk1", "assets/models/player_walk1.glb");
        _assetManager->LoadMesh("SpiderWalk2", "assets/models/player_walk2.glb");
        _assetManager->LoadMesh("SpiderWalk3", "assets/models/player_walk3.glb");
        _assetManager->LoadMesh("SpiderWalk4", "assets/models/player_walk4.glb");
        _assetManager->LoadMesh("SpiderWalk5", "assets/models/player_walk5.glb");
        _assetManager->LoadMesh("SpiderWalk6", "assets/models/player_walk6.glb");
    }

    void Game::LoadInitialScene() {
        _currentScene = std::make_unique<GameplayScene>();
        _currentScene->Load(*_registry, *_assetManager);
    }
}
