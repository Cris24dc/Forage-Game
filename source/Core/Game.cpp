#include <Core/Game.h>
#include <Core/GameplayScene.h>
#include <Components/Components.h>
#include <Graphics/Texture.h>
#include <Graphics/Window.h>
#include <ECS/Entity.h>

namespace Core {
    Game::Game(std::string name, int width, int height) 
    : _window(std::make_unique<Graphics::Window>(name, width, height)),
      _renderSystem(std::make_unique<Systems::RenderSystem>(width, height)),
      _animationSystem(std::make_unique<Systems::AnimationSystem>()),
      _movementSystem(std::make_unique<Systems::MovementSystem>()),
      _timer(std::make_unique<Timer>()),
      _registry(std::make_unique<ECS::Registry>()),
      _assetManager(std::make_unique<Core::AssetManager>()),
        _currentScene(std::make_unique<GameplayScene>())
    {
        // add components to registry
        _registry->registerComponent<Components::Transform>();
        _registry->registerComponent<Components::Sprite>();
        _registry->registerComponent<Components::Animation>();
        _registry->registerComponent<Components::PlayerInput>();

        // textures
        LoadAssets();

        // load initial scene
        LoadInitialScene();
    }

    Game::~Game() {}

    void Game::Run() {
        while (!_window->shouldClose()) {
            float dt = _timer->Tick();

            // system updates
            _animationSystem->update(*_registry, dt);
            _movementSystem->update(*_registry, dt, _window->getWindow());

            // reset
            _window->clear();
            
            // render
            _renderSystem->draw(*_registry);

            // get events
            _window->onUpdate();
        }
    }

    void Game::LoadAssets() {
        _assetManager->LoadTexture("PlayerIdle", "assets/textures/Player/Idle.png");
        _assetManager->LoadTexture("PlayerWalk", "assets/textures/Player/Walk.png");
        _assetManager->LoadTexture("Tree", "assets/textures/Objects/Maple_Tree.png");
        _assetManager->LoadTexture("Chicken", "assets/textures/Animals/Chicken_Blonde_Green.png");
    }

    void Game::LoadInitialScene() {
        _currentScene = std::make_unique<GameplayScene>();
        _currentScene->Load(*_registry, *_assetManager);
    }
}
