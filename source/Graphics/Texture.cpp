#include <Graphics/Texture.h>

#define STB_IMAGE_IMPLEMENTATION
#include <iostream>
#include <vendor/stbi/stb_image.h>
#include <vendor/glad/glad.h> 

#ifndef GL_TEXTURE_MAX_ANISOTROPY_EXT
#define GL_TEXTURE_MAX_ANISOTROPY_EXT 0x84FE
#define GL_MAX_TEXTURE_MAX_ANISOTROPY_EXT 0x84FF
#endif

namespace Graphics {
    Texture::Texture(const std::string& filepath) {
        stbi_set_flip_vertically_on_load(false);

        unsigned char* data = stbi_load(filepath.c_str(), &_width, &_height, &_nrChannels, 0);

        if (data) {
            GLenum format;
            GLenum internalFormat;
            
            if (_nrChannels == 1) {
                format = GL_RED;
                internalFormat = GL_R8;
            }
            else if (_nrChannels == 3) {
                format = GL_RGB;
                internalFormat = GL_RGB8; 
            }
            else if (_nrChannels == 4) {
                format = GL_RGBA;
                internalFormat = GL_RGBA8;
            }
            else {
                format = GL_RGB; 
                internalFormat = GL_RGB8;
            }

            glGenTextures(1, &_id);
            glBindTexture(GL_TEXTURE_2D, _id);

            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
            
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

            GLfloat maxAnisotropy = 0.0f;
            glGetFloatv(GL_MAX_TEXTURE_MAX_ANISOTROPY_EXT, &maxAnisotropy);
            glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_MAX_ANISOTROPY_EXT, (maxAnisotropy > 16.0f) ? 16.0f : maxAnisotropy);

            glTexImage2D(GL_TEXTURE_2D, 0, internalFormat, _width, _height, 0, format, GL_UNSIGNED_BYTE, data);
            glGenerateMipmap(GL_TEXTURE_2D);

            stbi_image_free(data);
        }
        else {
            std::cout << "Texture failed to load at path: " << filepath << std::endl;
        }
        
        glBindTexture(GL_TEXTURE_2D, 0);
    }

    Texture::~Texture() {
        glDeleteTextures(1, &_id);
    }

    void Texture::bind(GLenum textureUnit) const {
        glActiveTexture(textureUnit);
        glBindTexture(GL_TEXTURE_2D, _id);
    }

    void Texture::unbind() const {
        glBindTexture(GL_TEXTURE_2D, 0);
    }
}
