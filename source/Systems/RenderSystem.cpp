#include <Systems/RenderSystem.h>
#include <Graphics/Texture.h>

#include <vendor/glad/glad.h>
#include <glm/gtc/matrix_transform.hpp>
#include <iostream>

namespace Systems {
    RenderSystem::RenderSystem(int screenWidth, int screenHeight) 
        : _screenWidth(screenWidth), _screenHeight(screenHeight) 
    {
        _shader = std::make_unique<Graphics::Shader>("assets/shaders/default.vert", "assets/shaders/default.frag");
        _depthShader = std::make_unique<Graphics::Shader>("assets/shaders/shadow.vert", "assets/shaders/shadow.frag");
        
        _shader->use();
        _shader->setInt("texture_diffuse1", 0);
        _shader->setInt("texture_normal1", 1);
        _shader->setInt("shadowMap", 2);

        glGenFramebuffers(1, &_depthMapFBO);
        glGenTextures(1, &_depthMap);
        glBindTexture(GL_TEXTURE_2D, _depthMap);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_DEPTH_COMPONENT, SHADOW_WIDTH, SHADOW_HEIGHT, 0, GL_DEPTH_COMPONENT, GL_FLOAT, NULL);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_BORDER);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_BORDER);
        float borderColor[] = { 1.0, 1.0, 1.0, 1.0 };
        glTexParameterfv(GL_TEXTURE_2D, GL_TEXTURE_BORDER_COLOR, borderColor);

        glBindFramebuffer(GL_FRAMEBUFFER, _depthMapFBO);
        glFramebufferTexture2D(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_TEXTURE_2D, _depthMap, 0);
        glDrawBuffer(GL_NONE);
        glReadBuffer(GL_NONE);
        glBindFramebuffer(GL_FRAMEBUFFER, 0);
    }

    RenderSystem::~RenderSystem() {
        glDeleteFramebuffers(1, &_depthMapFBO);
        glDeleteTextures(1, &_depthMap);
    }

    void RenderSystem::draw(ECS::Registry& registry) {
        
        glm::mat4 view = glm::mat4(1.0f);
        glm::mat4 projection = glm::mat4(1.0f);
        glm::vec3 cameraPos = glm::vec3(0.0f);
        bool cameraFound = false;

        for (ECS::Entity e = 0; e < ECS::MaxEntities; e++) {
            if (registry.hasComponent<Components::Camera>(e) && registry.hasComponent<Components::Transform>(e)) {
                auto& cam = registry.getComponent<Components::Camera>(e);
                auto& transform = registry.getComponent<Components::Transform>(e);

                float aspectRatio = (float)_screenWidth / (float)_screenHeight;
                view = cam.getViewMatrix(transform.position);
                projection = cam.getProjectionMatrix(aspectRatio);
                cameraPos = transform.position;
                cameraFound = true;
                break;
            }
        }

        if (!cameraFound) {
             view = glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, 0.0f, -3.0f));
             projection = glm::perspective(glm::radians(45.0f), (float)_screenWidth/(float)_screenHeight, 0.1f, 100.0f);
        }

        glm::vec3 lightDir(0.5f, -1.0f, 0.5f);
        glm::vec3 lightColor(1.0f);
        float lightIntensity = 1.0f;

        for (ECS::Entity e = 0; e < ECS::MaxEntities; e++) {
            if (registry.hasComponent<Components::Light>(e) && registry.hasComponent<Components::Transform>(e)) {
                auto& light = registry.getComponent<Components::Light>(e);
                auto& transform = registry.getComponent<Components::Transform>(e);
                
                lightDir = glm::normalize(glm::vec3(0.0f) - transform.position);
                lightColor = light.color;
                lightIntensity = light.intensity;
                break;
            }
        }

        glm::mat4 lightProjection, lightView;
        glm::mat4 lightSpaceMatrix;
        
        float near_plane = 1.0f; 
        float far_plane = 500.0f; 
        float shadowSize = 200.0f;

        lightProjection = glm::ortho(-shadowSize, shadowSize, -shadowSize, shadowSize, near_plane, far_plane);
        
        glm::vec3 lightPosForShadow = cameraPos - (lightDir * 300.0f);
        lightView = glm::lookAt(lightPosForShadow, cameraPos, glm::vec3(0.0, 1.0, 0.0));
        
        lightSpaceMatrix = lightProjection * lightView;

        _depthShader->use();
        _depthShader->setMat4("lightSpaceMatrix", lightSpaceMatrix);

        glViewport(0, 0, SHADOW_WIDTH, SHADOW_HEIGHT);
        glBindFramebuffer(GL_FRAMEBUFFER, _depthMapFBO);
        glClear(GL_DEPTH_BUFFER_BIT);
        
        glCullFace(GL_FRONT);
        renderScene(registry, _depthShader.get());
        glCullFace(GL_BACK); 

        glBindFramebuffer(GL_FRAMEBUFFER, 0);

        glViewport(0, 0, _screenWidth, _screenHeight);
        
        _shader->use();
        _shader->setMat4("view", view);
        _shader->setMat4("projection", projection);
        _shader->setVec3("viewPos", cameraPos);
        _shader->setVec3("lightDir", lightDir);
        _shader->setVec3("lightColor", lightColor);
        _shader->setFloat("lightIntensity", lightIntensity);
        _shader->setMat4("lightSpaceMatrix", lightSpaceMatrix);

        glActiveTexture(GL_TEXTURE2);
        glBindTexture(GL_TEXTURE_2D, _depthMap);

        renderScene(registry, _shader.get());
    }
    
    void RenderSystem::renderScene(ECS::Registry& registry, Graphics::Shader* shader) {
        for (ECS::Entity e = 0; e < ECS::MaxEntities; e++) {
            if (registry.hasComponent<Components::Transform>(e) && registry.hasComponent<Components::MeshRenderer>(e)) {
                
                auto& transform = registry.getComponent<Components::Transform>(e);
                auto& renderer = registry.getComponent<Components::MeshRenderer>(e);

                glm::mat4 model = transform.getModelMatrix();
                shader->setMat4("model", model);

                if (shader == _shader.get()) {
                    shader->setVec3("objectColor", renderer.color);
                    shader->setFloat("materialShininess", renderer.shininess);
                    shader->setFloat("materialSpecular", renderer.specularStrength);
                    shader->setVec2("uvTiling", renderer.tiling);

                    shader->setBool("hasTexture", renderer.useTexture);

                    if (renderer.useTexture && renderer.texture) {
                        renderer.texture->bind(GL_TEXTURE0);
                    }

                    if (renderer.useTexture && renderer.normalMap) {
                        renderer.normalMap->bind(GL_TEXTURE1);
                        shader->setBool("hasNormalMap", true);
                    } else {
                        shader->setBool("hasNormalMap", false);
                    }
                }

                if (renderer.mesh) {
                    renderer.mesh->draw();
                }

                if (shader == _shader.get()) {
                    if (renderer.useTexture && renderer.texture) renderer.texture->unbind();
                    if (renderer.useTexture && renderer.normalMap) renderer.normalMap->unbind();
                }
            }
        }
    }
}
