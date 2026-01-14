#pragma once

#include <Graphics/Mesh.h>

#include <memory>
#include <string>

namespace Core {
    class MeshLoader {
    public:
        static std::shared_ptr<Graphics::Mesh> LoadGLB(const std::string& filepath);
    };
}
