#pragma once

#include <ECS/Registry.h>
#include <Components/Components.h>

#include <glm/glm.hpp>

namespace Systems {
    class CollisionSystem {
    private:
        glm::vec3 checkCollision(
            const Components::Transform& playerTrans, 
            const Components::BoxCollider& playerCollider,
            const Components::Transform& buildingTrans, 
            const Components::BoxCollider& buildingCollider
        );
        
    public:
        void update(ECS::Registry& registry);
    };
    
}