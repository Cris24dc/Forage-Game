#include <Core/Game.h>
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
      _registry(std::make_unique<ECS::Registry>())
    {
        // add components to registry
        _registry->registerComponent<Components::Transform>();
        _registry->registerComponent<Components::Sprite>();
        _registry->registerComponent<Components::Animation>();
        _registry->registerComponent<Components::PlayerInput>();

        // textures
        auto idleTexture = std::make_shared<Graphics::Texture>("assets/textures/Player/Idle.png");
        auto walkTexture = std::make_shared<Graphics::Texture>("assets/textures/Player/Walk.png");
        auto treeTexture = std::make_shared<Graphics::Texture>("assets/textures/Objects/Maple_Tree.png");
        auto chickenTexture = std::make_shared<Graphics::Texture>("assets/textures/Animals/Chicken_Blonde_Green.png");
        
        // tree
        ECS::Entity tree = _registry->CreateEntity();
        _registry->addComponent<Components::Transform>(tree, Components::Transform{
            .position = {500.0f, 500.0f},
            .scale = {200.0f, 200.0f}
        });
        _registry->addComponent<Components::Sprite>(tree, Components::Sprite{ 
            .texture = treeTexture,
            .rows = 1,
            .columns = 5,
            .currentColumn = 4
        });

        // tree
        ECS::Entity chicken = _registry->CreateEntity();
        _registry->addComponent<Components::Transform>(chicken, Components::Transform{
            .position = {500.0f, 100.0f},
            .scale = {75.0f, 75.0f}
        });
        _registry->addComponent<Components::Sprite>(chicken, Components::Sprite{});
        _registry->addComponent<Components::Animation>(chicken, Components::Animation{
            .currentDirection = Components::direction::Up,
            .stateTextures = {
                {Components::state::Idle, Components::Sprite{
                    .texture = chickenTexture,
                    .rows = 2,
                    .columns = 4
                }},
            }
        });

        // player
        ECS::Entity player = _registry->CreateEntity();
        _registry->addComponent<Components::Transform>(player, Components::Transform{
            .position = {100.0f, 100.0f},
            .scale = {200.0f, 200.0f}
        });
        _registry->addComponent<Components::Sprite>(player, Components::Sprite{});
        _registry->addComponent<Components::Animation>(player, Components::Animation{
            .currentDirection = Components::direction::Right,
            .stateTextures = {
                {Components::state::Idle, Components::Sprite{
                    .texture = idleTexture,
                    .rows = 3,
                    .columns = 4
                }},
                {Components::state::Walk, Components::Sprite{
                    .texture = walkTexture,
                    .rows = 3,
                    .columns = 6
                }}
            }
        });
        _registry->addComponent<Components::PlayerInput>(player, Components::PlayerInput{});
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
}
