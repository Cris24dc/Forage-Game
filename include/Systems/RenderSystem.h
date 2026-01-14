#pragma once

#include <Graphics/Shader.h>
#include <ECS/Registry.h>
#include <ECS/Entity.h>
#include <Components/Components.h>

#include <memory>
#include <glm/glm.hpp>

namespace Systems {
    class RenderSystem {
    private:
        int _screenWidth, _screenHeight;
        std::unique_ptr<Graphics::Shader> _shader;
        std::unique_ptr<Graphics::Shader> _depthShader;
        
        unsigned int _depthMapFBO;
        unsigned int _depthMap;
        const unsigned int SHADOW_WIDTH = 4096, SHADOW_HEIGHT = 4096;

        void renderScene(ECS::Registry& registry, Graphics::Shader* shader);

    public:
        RenderSystem(int screenWidth, int screenHeight);
        ~RenderSystem();

        void draw(ECS::Registry& registry);
    
        void setScreenSize(int width, int height) {
            _screenWidth = width;
            _screenHeight = height;
        }
    };
}
