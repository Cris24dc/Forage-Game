#pragma once

#include <Graphics/Texture.h>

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
            return _textures.at(name);
        }

    private:
        std::map<std::string, std::shared_ptr<Graphics::Texture>> _textures;
    };
}
