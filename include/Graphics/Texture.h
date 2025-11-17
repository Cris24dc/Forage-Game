#pragma once

#include <string>
#include <cstdint>
#include <vendor/glad/glad.h>

namespace Graphics {
    class Texture {
    private:
        GLuint _id;
        int _width;
        int _height;
        int _nrChannels;

    public:
        Texture(const std::string& filepath);
        ~Texture();

        int getWidth() {
            return _width;
        }
        int getHeight() {
            return _height;
        }

        void bind(GLenum textureUnit = GL_TEXTURE0) const;
        void unbind() const;
    };
}
