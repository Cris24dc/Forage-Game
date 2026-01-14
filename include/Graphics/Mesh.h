#pragma once

#include <vector>
#include <cstdint>
#include <glm/glm.hpp>

namespace Graphics {
    struct Vertex {
        glm::vec3 Position;
        glm::vec3 Normal;
        glm::vec2 TexCoords;
        glm::vec3 Tangent;
    };

    class Mesh {
    private:
        std::uint32_t _vao, _vbo, _ebo;
        std::uint32_t _indexCount;

        glm::vec3 _minBound;
        glm::vec3 _maxBound;
        
        void setupMesh(const std::vector<Vertex>& vertices, const std::vector<unsigned int>& indices);

    public:
        Mesh(); 
        Mesh(const std::vector<Vertex>& vertices, const std::vector<unsigned int>& indices);
        ~Mesh();

        void draw() const;

        glm::vec3 getMinBound() const { return _minBound; }
        glm::vec3 getMaxBound() const { return _maxBound; }
        void setBounds(const glm::vec3& min, const glm::vec3& max) { _minBound = min; _maxBound = max; }
    };
}
