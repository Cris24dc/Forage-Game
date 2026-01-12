#pragma once

#include <Graphics/Texture.h>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <memory>
#include <map>
#include <cstdint>

namespace Components {
    enum class direction {
        Up,
        Down,
        Left,
        Right
    };

    enum class state {
        Idle,
        Walk,
    };

    struct Transform {
        glm::vec2 position{0.0f, 0.0f};
        glm::vec2 scale{6.0f, 6.0f};
        float rotation{0.0f};
        uint32_t sortingOrder{0};
    };

    struct Sprite {
        std::shared_ptr<Graphics::Texture> texture{nullptr};
        glm::vec3 color{1.0f, 1.0f, 1.0f};
        glm::vec2 uvScale{1.0f, 1.0f};
        glm::vec2 uvOffset{0.0f, 0.0f};
        bool flipX{false};

        int rows{1};
        int columns{1};
        int currentRow{0};
        int currentColumn{0};

        void updateUVs() {
            uvScale = glm::vec2(1.0f / columns, 1.0f / rows);
            uvOffset = glm::vec2(currentColumn * uvScale.x, currentRow * uvScale.y);
        }

        void setSpriteSheetCell(int row, int col) {
            currentRow = row;
            currentColumn = col;
            updateUVs();
        }
    };

    struct Animation {
        // animation sprite states
        direction currentDirection = direction::Down;
        state currentState = state::Idle;
        std::map<state, Sprite> stateTextures;
        // animation time
        float frameDuration = 0.2f;
        float elapsedTime = 0.0f;
        int currentFrame = 0;
    };

    struct PlayerInput {
        float speed = 300.0f;
    };
}
