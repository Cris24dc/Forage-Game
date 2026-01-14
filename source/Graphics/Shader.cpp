#include <Graphics/Shader.h>

#include <sstream>
#include <fstream>
#include <iostream>
#include <vendor/glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/gtc/type_ptr.hpp>

namespace Graphics {
    Shader::Shader(const std::string &vertexSource, const std::string &fragmentSource) {
        createProgram(vertexSource, fragmentSource);
    }

    Shader::~Shader() {
        glDeleteProgram(_programID);
    }

    std::string Shader::loadShader(const std::string &filename) {
        std::ifstream file(filename);
        std::stringstream stream;
        stream << file.rdbuf();
        file.close();
        return stream.str();
    }

    void Shader::createProgram(const std::string &vertexSource, const std::string &fragmentSource) {
        std::string vertexSourceString = loadShader(vertexSource);
        const char* GLvertexSource = vertexSourceString.c_str();
        std::string fragmentSourceString = loadShader(fragmentSource);
        const char* GLfragmentSource = fragmentSourceString.c_str();

        GLuint vertexShader = glCreateShader(GL_VERTEX_SHADER);
        glShaderSource(vertexShader, 1, &GLvertexSource, nullptr);
        glCompileShader(vertexShader);
        
        GLuint fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
        glShaderSource(fragmentShader, 1, &GLfragmentSource, nullptr);
        glCompileShader(fragmentShader);

        _programID = glCreateProgram();
        glAttachShader(_programID, vertexShader);
        glAttachShader(_programID, fragmentShader);
        glLinkProgram(_programID);

        glDeleteShader(vertexShader);
        glDeleteShader(fragmentShader);
    }

    void Shader::use() const {
        glUseProgram(_programID);
    }

    std::uint32_t Shader::getProgramID() const {
        return _programID;
    }

    void Shader::setBool(const std::string &name, bool value) const {
        glUniform1i(glGetUniformLocation(_programID, name.c_str()), (int)value);
    }
    void Shader::setInt(const std::string &name, int value) const {
        glUniform1i(glGetUniformLocation(_programID, name.c_str()), value);
    }
    void Shader::setFloat(const std::string &name, float value) const {
        glUniform1f(glGetUniformLocation(_programID, name.c_str()), value);
    }
    void Shader::setVec2(const std::string &name, const glm::vec2 &value) const {
        glUniform2fv(glGetUniformLocation(_programID, name.c_str()), 1, &value[0]);
    }
    void Shader::setVec3(const std::string &name, const glm::vec3 &value) const {
        glUniform3fv(glGetUniformLocation(_programID, name.c_str()), 1, &value[0]);
    }
    void Shader::setMat4(const std::string &name, const glm::mat4 &mat) const {
        glUniformMatrix4fv(glGetUniformLocation(_programID, name.c_str()), 1, GL_FALSE, glm::value_ptr(mat));
    }
}
