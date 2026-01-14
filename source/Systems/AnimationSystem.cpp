#include <Systems/AnimationSystem.h>
#include <Components/Components.h>

#include <GLFW/glfw3.h>

namespace Systems {
    void AnimationSystem::update(ECS::Registry& registry, float dt, GLFWwindow* window) {
        for (ECS::Entity e = 0; e < ECS::MaxEntities; e++) {
            if (registry.hasComponent<Components::Animator>(e) && 
                registry.hasComponent<Components::MeshRenderer>(e) &&
                registry.hasComponent<Components::PlayerInput>(e)) {

                auto& animator = registry.getComponent<Components::Animator>(e);
                auto& renderer = registry.getComponent<Components::MeshRenderer>(e);
                auto& input = registry.getComponent<Components::PlayerInput>(e);

                if (!input.isGrounded) {
                    if (animator.walkFrames.size() > 2) {
                        renderer.mesh = animator.walkFrames[2]; 
                    }
                    continue; 
                }

                bool keyPressed = (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS ||
                                   glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS ||
                                   glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS ||
                                   glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS);

                if (keyPressed) {
                    animator.isMoving = true;
                    
                    float currentFrameDuration = input.isSprinting ? 0.05f : 0.09f;

                    animator.frameTime += dt;

                    if (animator.frameTime >= currentFrameDuration) {
                        animator.frameTime = 0.0f;
                        animator.currentFrameIndex++;
                        
                        if (animator.currentFrameIndex >= animator.walkFrames.size()) {
                            animator.currentFrameIndex = 0;
                        }

                        if (!animator.walkFrames.empty()) {
                            renderer.mesh = animator.walkFrames[animator.currentFrameIndex];
                        }
                    }
                } else {
                    animator.isMoving = false;
                    animator.frameTime = 0.0f;
                    animator.currentFrameIndex = 0;
                    
                    if (animator.idleMesh) {
                        renderer.mesh = animator.idleMesh;
                    }
                }
            }
        }
    }
}
