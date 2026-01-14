#pragma once

#include <ECS/Entity.h>

namespace ECS {
    class IComponentArray {
    public:
        virtual ~IComponentArray() = default;
        virtual void EntityDestroyed(Entity entity) = 0;
    };
}
