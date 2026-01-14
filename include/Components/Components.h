#pragma once

#include <Graphics/Texture.h>
#include <Graphics/Mesh.h>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <memory>
#include <vector>

namespace Components {
    struct Transform {
        glm::vec3 position{0.0f, 0.0f, 0.0f};
        glm::vec3 rotation{0.0f, 0.0f, 0.0f}; 
        glm::vec3 scale{1.0f, 1.0f, 1.0f};
        
        glm::mat4 getModelMatrix() const {
            glm::mat4 model = glm::mat4(1.0f);
            model = glm::translate(model, position);
            model = glm::rotate(model, glm::radians(rotation.x), glm::vec3(1, 0, 0));
            model = glm::rotate(model, glm::radians(rotation.y), glm::vec3(0, 1, 0));
            model = glm::rotate(model, glm::radians(rotation.z), glm::vec3(0, 0, 1));
            model = glm::scale(model, scale);
            return model;
        }
    };

    struct MeshRenderer {
        std::shared_ptr<Graphics::Mesh> mesh;
        std::shared_ptr<Graphics::Texture> texture;
        std::shared_ptr<Graphics::Texture> normalMap;
        glm::vec3 color{1.0f, 1.0f, 1.0f}; 
        float shininess{32.0f};
        float specularStrength{0.5f};
        glm::vec2 tiling{1.0f, 1.0f}; 
        bool useTexture{true};
    };

    struct BoxCollider {
        glm::vec3 minLocal{0.0f};
        glm::vec3 maxLocal{0.0f};
        bool isStatic{true};
    };

    struct Camera {
        float fov{45.0f}; 
        float nearPlane{0.1f};
        float farPlane{2000.0f};
        glm::vec3 up{0.0f, 1.0f, 0.0f};
        glm::vec3 front{0.0f, -0.5f, -1.0f}; 
        
        glm::mat4 getViewMatrix(const glm::vec3& position) const {
            return glm::lookAt(position, position + front, up);
        }

        glm::mat4 getProjectionMatrix(float aspectRatio) const {
            return glm::perspective(glm::radians(fov), aspectRatio, nearPlane, farPlane);
        }
    };

    struct Light {
        glm::vec3 color{1.0f, 1.0f, 1.0f};
        float intensity{1.0f};
    };

    struct PlayerInput {
        float speed = 16.0f;
        float sprintSpeed = 26.0f;
        float jumpForce = 35.0f;
        float gravity = -90.0f;
        float verticalVelocity = 0.0f;
        bool isGrounded = true;
        bool isSprinting = false;
    };

    struct Animator {
        std::shared_ptr<Graphics::Mesh> idleMesh;
        std::vector<std::shared_ptr<Graphics::Mesh>> walkFrames;
        float frameTime = 0.0f;
        float frameDuration = 0.09f; 
        int currentFrameIndex = 0;
        bool isMoving = false;
    };

    struct Projectile {
        glm::vec3 velocity{0.0f};
        float lifetime{0.0f};
    };
}
