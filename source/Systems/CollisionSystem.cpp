#include <Systems/CollisionSystem.h>

#include <vector>
#include <algorithm>
#include <glm/gtc/matrix_inverse.hpp>

namespace Systems {
    void CollisionSystem::update(ECS::Registry& registry) {
        std::vector<ECS::Entity> dynamicEntities;
        std::vector<ECS::Entity> staticEntities;

        for (ECS::Entity e = 0; e < ECS::MaxEntities; e++) {
            if (registry.hasComponent<Components::BoxCollider>(e) && registry.hasComponent<Components::Transform>(e)) {
                auto& collider = registry.getComponent<Components::BoxCollider>(e);
                if (collider.isStatic) {
                    staticEntities.push_back(e);
                } else {
                    dynamicEntities.push_back(e);
                }
            }
        }

        for (auto dynamicEnt : dynamicEntities) {
            auto& transformA = registry.getComponent<Components::Transform>(dynamicEnt);
            auto& colliderA = registry.getComponent<Components::BoxCollider>(dynamicEnt);
            
            for (auto staticEnt : staticEntities) {
                auto& transformB = registry.getComponent<Components::Transform>(staticEnt);
                auto& colliderB = registry.getComponent<Components::BoxCollider>(staticEnt);

                glm::vec3 penetration = checkCollision(transformA, colliderA, transformB, colliderB);

                if (glm::length(penetration) > 0.0001f) {
                    transformA.position += penetration;
                }
            }
        }
    }

    glm::vec3 CollisionSystem::checkCollision(
        const Components::Transform& playerTrans, 
        const Components::BoxCollider& playerCollider,
        const Components::Transform& buildingTrans, 
        const Components::BoxCollider& buildingCollider) 
    {
        float playerWidth = (playerCollider.maxLocal.x - playerCollider.minLocal.x) * playerTrans.scale.x;
        float playerDepth = (playerCollider.maxLocal.z - playerCollider.minLocal.z) * playerTrans.scale.z;
        float playerRadius = std::max(playerWidth, playerDepth) * 0.4f;

        glm::vec3 localCenterOffset = (playerCollider.minLocal + playerCollider.maxLocal) * 0.5f;
        glm::vec3 playerWorldPos = playerTrans.position + (localCenterOffset * playerTrans.scale);

        glm::mat4 buildingModel = buildingTrans.getModelMatrix();
        glm::mat4 buildingInverse = glm::inverse(buildingModel);

        glm::vec4 pLocal = buildingInverse * glm::vec4(playerWorldPos, 1.0f);
        glm::vec3 playerLocalPos = glm::vec3(pLocal);

        float maxBuildingScale = std::max(buildingTrans.scale.x, std::max(buildingTrans.scale.y, buildingTrans.scale.z));
        float playerRadiusLocal = playerRadius / maxBuildingScale;

        glm::vec3 bMin = buildingCollider.minLocal;
        glm::vec3 bMax = buildingCollider.maxLocal;

        glm::vec3 closestPoint;
        closestPoint.x = std::max(bMin.x, std::min(playerLocalPos.x, bMax.x));
        closestPoint.y = std::max(bMin.y, std::min(playerLocalPos.y, bMax.y));
        closestPoint.z = std::max(bMin.z, std::min(playerLocalPos.z, bMax.z));

        glm::vec3 difference = playerLocalPos - closestPoint;
        float distanceSquared = glm::dot(difference, difference);

        if (distanceSquared < (playerRadiusLocal * playerRadiusLocal) && distanceSquared > 0.00001f) {
            
            float distance = std::sqrt(distanceSquared);
            float penetrationDepth = playerRadiusLocal - distance;

            glm::vec3 correctionLocal = glm::normalize(difference) * penetrationDepth;

            glm::mat3 rotationScaleMatrix = glm::mat3(buildingModel);
            glm::vec3 correctionWorld = rotationScaleMatrix * correctionLocal;

            return correctionWorld;
        }

        if (distanceSquared <= 0.00001f) {
             return glm::vec3(0.0f); 
        }

        return glm::vec3(0.0f);
    }
}
