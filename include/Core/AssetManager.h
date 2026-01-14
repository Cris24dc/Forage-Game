#pragma once

#include <Graphics/Texture.h>
#include <Graphics/Mesh.h>
#include <Core/MeshLoader.h>

#include <map>
#include <string>
#include <memory>

namespace Core {
    class AssetManager {
    public:
        void LoadTexture(const std::string& name, const std::string& path) {
            auto texture = std::make_shared<Graphics::Texture>(path);
            _textures[name] = texture;
        }

        std::shared_ptr<Graphics::Texture> GetTexture(const std::string& name) {
            if (_textures.find(name) != _textures.end()) return _textures.at(name);
            return nullptr; 
        }

        void LoadMesh(const std::string& name, const std::string& path) {
            auto mesh = MeshLoader::LoadGLB(path);
            if (mesh) {
                _meshes[name] = mesh;
            }
        }

        std::shared_ptr<Graphics::Mesh> GetMesh(const std::string& name) {
             if (_meshes.find(name) != _meshes.end()) return _meshes.at(name);
             return nullptr;
        }

    private:
        std::map<std::string, std::shared_ptr<Graphics::Texture>> _textures;
        std::map<std::string, std::shared_ptr<Graphics::Mesh>> _meshes;
    };
}
