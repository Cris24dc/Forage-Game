#include <Systems/MovementSystem.h>
#include <Components/Components.h>

#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtx/vector_angle.hpp>

namespace Systems {
    void MovementSystem::update(ECS::Registry& registry, float dt, GLFWwindow* window) {
        Components::Transform* playerTransform = nullptr;
        Components::PlayerInput* playerInput = nullptr;
        Components::Transform* cameraTransform = nullptr;

        for (ECS::Entity e = 0; e < ECS::MaxEntities; e++) {
            if (registry.hasComponent<Components::PlayerInput>(e) && 
                registry.hasComponent<Components::Transform>(e)) {
                playerInput = &registry.getComponent<Components::PlayerInput>(e);
                playerTransform = &registry.getComponent<Components::Transform>(e);
            }

            if (registry.hasComponent<Components::Camera>(e) && 
                registry.hasComponent<Components::Transform>(e)) {
                cameraTransform = &registry.getComponent<Components::Transform>(e);
            }
        }

        if (!playerTransform || !playerInput) return;

        playerInput->isSprinting = (glfwGetKey(window, GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS);
        float currentSpeed = playerInput->isSprinting ? playerInput->sprintSpeed : playerInput->speed;

        glm::vec3 direction(0.0f);

        if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) direction.z -= 1.0f;
        if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) direction.z += 1.0f;
        if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) direction.x -= 1.0f;
        if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) direction.x += 1.0f;

        if (glm::length(direction) > 0.0f) {
            direction = glm::normalize(direction);
            
            playerTransform->position.x += direction.x * currentSpeed * dt;
            playerTransform->position.z += direction.z * currentSpeed * dt;

            float targetAngle = glm::degrees(atan2(direction.x, direction.z));
            playerTransform->rotation.y = targetAngle; 
        }

        if (glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS && playerInput->isGrounded) {
            playerInput->verticalVelocity = playerInput->jumpForce;
            playerInput->isGrounded = false;
        }

        playerInput->verticalVelocity += playerInput->gravity * dt;
        playerTransform->position.y += playerInput->verticalVelocity * dt;

        float groundLevel = 0.0f; 
        float playerHalfHeight = 5.0f;

        if (playerTransform->position.y <= groundLevel + playerHalfHeight) {
            playerTransform->position.y = groundLevel + playerHalfHeight;
            playerInput->verticalVelocity = 0.0f;
            playerInput->isGrounded = true;
        } else {
            playerInput->isGrounded = false;
        }

        if (cameraTransform) {
            glm::vec3 cameraOffset(0.0f, 20.0f, 35.0f);
            cameraTransform->position = playerTransform->position + cameraOffset;
        }
    }
}
