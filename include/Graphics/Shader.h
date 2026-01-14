#pragma once

#include <string>
#include <cstdint>
#include <glm/glm.hpp>

namespace Graphics {
    class Shader {
    private:
        std::uint32_t _programID;
        std::string loadShader(const std::string &filename);
        void createProgram(const std::string &vertexSource, const std::string &fragmentSource);
        
    public:
        Shader(const std::string &vertexSource, const std::string &fragmentSource);
        ~Shader();
        
        void use() const;
        std::uint32_t getProgramID() const;

        void setBool(const std::string &name, bool value) const;
        void setInt(const std::string &name, int value) const;
        void setFloat(const std::string &name, float value) const;
        void setVec2(const std::string &name, const glm::vec2 &value) const;
        void setVec3(const std::string &name, const glm::vec3 &value) const;
        void setMat4(const std::string &name, const glm::mat4 &mat) const;
    };
}
