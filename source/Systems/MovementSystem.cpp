#include <Systems/MovementSystem.h>
#include <ECS/Entity.h>
#include <Components/Components.h>

#include <GLFW/glfw3.h>

namespace Systems {
    void MovementSystem::update(ECS::Registry& registry, float dt, GLFWwindow* window) {
        for (ECS::Entity e = 0; e < ECS::MaxEntities; e++) {
            if (registry.hasComponent<Components::Animation>(e) &&
                registry.hasComponent<Components::PlayerInput>(e) &&
                registry.hasComponent<Components::Transform>(e))
            {
                auto& anim = registry.getComponent<Components::Animation>(e);
                auto& input = registry.getComponent<Components::PlayerInput>(e);
                auto& transform = registry.getComponent<Components::Transform>(e);

                glm::vec2 direction(0.0f, 0.0f);
                input.speed = 200.0f;
                anim.frameDuration = 0.2f;

                if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) {
                    direction.y += 1.0f;
                    anim.currentDirection = Components::direction::Up;
                }
                if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) {
                    direction.y -= 1.0f;
                    anim.currentDirection = Components::direction::Down;
                }
                if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) {
                    direction.x -= 1.0f;
                    anim.currentDirection = Components::direction::Left;
                }
                if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) {
                    direction.x += 1.0f;
                    anim.currentDirection = Components::direction::Right;
                }
                if (glfwGetKey(window, GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS) {
                    input.speed *= 1.5f;
                    anim.frameDuration = 0.1f;
                }

                if (glm::length(direction) > 0.0f) {
                    direction = glm::normalize(direction);
                    transform.position += direction * input.speed * dt;
                    anim.currentState = Components::state::Walk;
                }
                else {
                    anim.currentState = Components::state::Idle;
                }
            }
        }
    }
}