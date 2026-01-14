#define TINYGLTF_IMPLEMENTATION
#define STB_IMAGE_WRITE_IMPLEMENTATION

#include <Core/MeshLoader.h>

#include <iostream>
#include <limits>
#include <vendor/tinygltf/tiny_gltf.h>
#include <vendor/json/json.hpp>

namespace Core {
    std::shared_ptr<Graphics::Mesh> MeshLoader::LoadGLB(const std::string& filepath) {
        tinygltf::Model model;
        tinygltf::TinyGLTF loader;
        std::string err;
        std::string warn;

        bool ret = loader.LoadBinaryFromFile(&model, &err, &warn, filepath);

        if (!warn.empty()) std::cout << "GLB Warning: " << warn << std::endl;
        if (!err.empty()) std::cout << "GLB Error: " << err << std::endl;
        if (!ret) {
            std::cout << "Failed to parse glTF: " << filepath << std::endl;
            return nullptr;
        }

        std::vector<Graphics::Vertex> vertices;
        std::vector<unsigned int> indices;

        if (model.meshes.size() > 0) {
            const auto& mesh = model.meshes[0];
            const auto& primitive = mesh.primitives[0];

            const unsigned char* bufferPos = nullptr;
            const unsigned char* bufferNorm = nullptr;
            const unsigned char* bufferTex = nullptr;
            const unsigned char* bufferTan = nullptr;

            int stridePos = 0;
            int strideNorm = 0;
            int strideTex = 0;
            int strideTan = 0;
            
            int typeTex = -1; 

            size_t vertexCount = 0;

            if (primitive.attributes.find("POSITION") != primitive.attributes.end()) {
                const auto& accessor = model.accessors[primitive.attributes.at("POSITION")];
                const auto& bufferView = model.bufferViews[accessor.bufferView];
                bufferPos = &model.buffers[bufferView.buffer].data[bufferView.byteOffset + accessor.byteOffset];
                stridePos = accessor.ByteStride(bufferView) ? accessor.ByteStride(bufferView) : sizeof(float) * 3;
                vertexCount = accessor.count;
            }

            if (primitive.attributes.find("NORMAL") != primitive.attributes.end()) {
                const auto& accessor = model.accessors[primitive.attributes.at("NORMAL")];
                const auto& bufferView = model.bufferViews[accessor.bufferView];
                bufferNorm = &model.buffers[bufferView.buffer].data[bufferView.byteOffset + accessor.byteOffset];
                strideNorm = accessor.ByteStride(bufferView) ? accessor.ByteStride(bufferView) : sizeof(float) * 3;
            }

            if (primitive.attributes.find("TEXCOORD_0") != primitive.attributes.end()) {
                const auto& accessor = model.accessors[primitive.attributes.at("TEXCOORD_0")];
                const auto& bufferView = model.bufferViews[accessor.bufferView];
                bufferTex = &model.buffers[bufferView.buffer].data[bufferView.byteOffset + accessor.byteOffset];
                strideTex = accessor.ByteStride(bufferView) ? accessor.ByteStride(bufferView) : sizeof(float) * 2;
                typeTex = accessor.componentType; 
            }

            if (primitive.attributes.find("TANGENT") != primitive.attributes.end()) {
                const auto& accessor = model.accessors[primitive.attributes.at("TANGENT")];
                const auto& bufferView = model.bufferViews[accessor.bufferView];
                bufferTan = &model.buffers[bufferView.buffer].data[bufferView.byteOffset + accessor.byteOffset];
                strideTan = accessor.ByteStride(bufferView) ? accessor.ByteStride(bufferView) : sizeof(float) * 4;
            }

            glm::vec3 minBound(std::numeric_limits<float>::max());
            glm::vec3 maxBound(std::numeric_limits<float>::lowest());

            for (size_t i = 0; i < vertexCount; ++i) {
                Graphics::Vertex v;

                if (bufferPos) {
                    const float* pos = reinterpret_cast<const float*>(bufferPos + i * stridePos);
                    v.Position = glm::vec3(pos[0], pos[1], pos[2]);
                    
                    minBound = glm::min(minBound, v.Position);
                    maxBound = glm::max(maxBound, v.Position);
                }

                if (bufferNorm) {
                    const float* norm = reinterpret_cast<const float*>(bufferNorm + i * strideNorm);
                    v.Normal = glm::vec3(norm[0], norm[1], norm[2]);
                } else {
                    v.Normal = glm::vec3(0.0f, 1.0f, 0.0f);
                }

                if (bufferTex) {
                    float u = 0.0f;
                    float vt = 0.0f;

                    if (typeTex == TINYGLTF_COMPONENT_TYPE_FLOAT) {
                        const float* uv = reinterpret_cast<const float*>(bufferTex + i * strideTex);
                        u = uv[0];
                        vt = uv[1];
                    }
                    else if (typeTex == TINYGLTF_COMPONENT_TYPE_UNSIGNED_SHORT) {
                        const unsigned short* uv = reinterpret_cast<const unsigned short*>(bufferTex + i * strideTex);
                        u = uv[0] / 65535.0f;
                        vt = uv[1] / 65535.0f;
                    }
                    else if (typeTex == TINYGLTF_COMPONENT_TYPE_UNSIGNED_BYTE) {
                         const unsigned char* uv = reinterpret_cast<const unsigned char*>(bufferTex + i * strideTex);
                         u = uv[0] / 255.0f;
                         vt = uv[1] / 255.0f;
                    }

                    v.TexCoords = glm::vec2(u, vt);
                } else {
                    v.TexCoords = glm::vec2(0.0f, 0.0f);
                }

                if (bufferTan) {
                    const float* tan = reinterpret_cast<const float*>(bufferTan + i * strideTan);
                    v.Tangent = glm::vec3(tan[0], tan[1], tan[2]);
                } else {
                    v.Tangent = glm::vec3(0.0f);
                }

                vertices.push_back(v);
            }

            if (primitive.indices >= 0) {
                const auto& accessor = model.accessors[primitive.indices];
                const auto& bufferView = model.bufferViews[accessor.bufferView];
                const auto& buffer = model.buffers[bufferView.buffer];

                if (accessor.componentType == TINYGLTF_COMPONENT_TYPE_UNSIGNED_SHORT) { 
                    const unsigned short* buf = reinterpret_cast<const unsigned short*>(&buffer.data[bufferView.byteOffset + accessor.byteOffset]);
                    for (size_t k = 0; k < accessor.count; ++k) {
                        indices.push_back(static_cast<unsigned int>(buf[k]));
                    }
                } 
                else if (accessor.componentType == TINYGLTF_COMPONENT_TYPE_UNSIGNED_INT) { 
                    const unsigned int* buf = reinterpret_cast<const unsigned int*>(&buffer.data[bufferView.byteOffset + accessor.byteOffset]);
                    for (size_t k = 0; k < accessor.count; ++k) {
                        indices.push_back(buf[k]);
                    }
                }
                else if (accessor.componentType == TINYGLTF_COMPONENT_TYPE_UNSIGNED_BYTE) {
                    const unsigned char* buf = reinterpret_cast<const unsigned char*>(&buffer.data[bufferView.byteOffset + accessor.byteOffset]);
                    for (size_t k = 0; k < accessor.count; ++k) {
                        indices.push_back(static_cast<unsigned int>(buf[k]));
                    }
                }
            }
            
            auto meshPtr = std::make_shared<Graphics::Mesh>(vertices, indices);
            meshPtr->setBounds(minBound, maxBound);
            return meshPtr;
        }
        
        return std::make_shared<Graphics::Mesh>(vertices, indices);
    }
}
