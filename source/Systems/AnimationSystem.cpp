#include <Systems/AnimationSystem.h>
#include <ECS/Entity.h>
#include <Components/Components.h>

namespace Systems {
    void AnimationSystem::update(ECS::Registry& registry, float dt) {
        for (ECS::Entity e = 0; e < ECS::MaxEntities; e++) {
            if (registry.hasComponent<Components::Sprite>(e) &&
                registry.hasComponent<Components::Animation>(e))
            {
                int row, col;
                auto& sprite = registry.getComponent<Components::Sprite>(e);
                auto& anim = registry.getComponent<Components::Animation>(e);

                auto it = anim.stateTextures.find(anim.currentState);
                if (it != anim.stateTextures.end()) {
                    auto& stateSprite = it->second;
                    if (sprite.texture != stateSprite.texture) {
                        sprite.texture = stateSprite.texture;
                        sprite.rows = stateSprite.rows;
                        sprite.columns = stateSprite.columns;
                    }
                }

                anim.elapsedTime += dt;
                if (anim.elapsedTime >= anim.frameDuration) {
                    anim.elapsedTime -= anim.frameDuration;
                    anim.currentFrame = (anim.currentFrame + 1) % sprite.columns;
                }
                
                // set column
                col = anim.currentFrame;
                
                // set row
                sprite.flipX = false;
                switch (anim.currentDirection) {
                    case Components::direction::Down:
                        row = 2;
                        break;
                    case Components::direction::Up:
                        row = 1;
                        break;
                    case Components::direction::Right:
                        row = 0;
                        break;
                    case Components::direction::Left:
                        row = 0;
                        sprite.flipX = true;
                        break;
                }

                // update sprite
                sprite.setSpriteSheetCell(row, col);
            }
        }
    }
}