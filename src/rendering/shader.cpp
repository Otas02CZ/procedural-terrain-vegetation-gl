// FILE: shader.cpp
// PROJECT: Modelling and visualization of terrain with vegetation in OpenGL
// AUTHOR: Otakar Kočí <xkocio00@stud.fit.vutbr.cz>
// DATE: 2026
// NOTE: Represents single shader program, loading, compilation, uniforms ...

#include "shader.hpp"

namespace rendering {

Shader::Shader(const std::string& vertexPath, const std::string& fragPath) {
    id = assembleShader({
        loadCompileShader(GL_VERTEX_SHADER, vertexPath),
        loadCompileShader(GL_FRAGMENT_SHADER, fragPath)
    });
    std::cout << "shader prog ready, vert: " << vertexPath << " frag: " << fragPath << std::endl;
}

Shader::Shader(const std::string& vertexPath, const std::string& controlPath, const std::string& evalPath, const std::string& fragPath) {
    id = assembleShader({
        loadCompileShader(GL_VERTEX_SHADER, vertexPath),
        loadCompileShader(GL_TESS_CONTROL_SHADER, controlPath),
        loadCompileShader(GL_TESS_EVALUATION_SHADER, evalPath),
        loadCompileShader(GL_FRAGMENT_SHADER, fragPath)
    });
    std::cout << "shader prog ready, vert: " << vertexPath << " tesc: " << controlPath
        << " tese: " << evalPath << " frag: " << fragPath << std::endl;
}

Shader::~Shader() {
    glDeleteProgram(id);
}


std::string Shader::readFile(const std::string& path) {
    std::ifstream file(RESOURCE_DIR "/shaders/" + path);

    if (!file) {
        throw std::runtime_error("Failed to open file: " + path);
    }

    std::ostringstream contents;
    contents << file.rdbuf();

    return contents.str();
}


unsigned int Shader::loadCompileShader(GLenum type, const std::string& path) {
    unsigned int shader;
    shader = glCreateShader(type);
    std::string common = readFile("common.glsl");
    std::string source = readFile(path);

    // add shader header, include common.glsl, keep line numbers in errors
    const char* sources[] = {"#version 460 core\n", common.c_str(), "#line 1\n", source.c_str()};
    glShaderSource(shader, 4, sources, NULL);
    glCompileShader(shader);

    int  success;
    char infoLog[512];
    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
    if(!success) {
        glGetShaderInfoLog(shader, 512, NULL, infoLog); 
        throw std::runtime_error("Failed to compile shader: " + path + "\n" + infoLog);
    }

    return shader;
}

unsigned int Shader::assembleShader(const std::vector<unsigned int>& shaders) {
    unsigned int shaderProgram;
    shaderProgram = glCreateProgram();
    for (unsigned int shader : shaders) {
        glAttachShader(shaderProgram, shader);
    }
    glLinkProgram(shaderProgram);
    int  success;
    char infoLog[512];
    glGetProgramiv(shaderProgram, GL_LINK_STATUS, &success);
    if(!success) {
        glGetProgramInfoLog(shaderProgram, 512, NULL, infoLog);
        throw std::runtime_error(std::string("Failed to link shader program\n") + infoLog);
    }

    for (unsigned int shader : shaders) {
        glDeleteShader(shader);
    }

    return shaderProgram;
}

void Shader::activate() {
    glUseProgram(id);
}

void Shader::setBool(const std::string& name, bool value) const {
    glUniform1i(glGetUniformLocation(id, name.c_str()), (int)value);
}

void Shader::setBool(const std::string& name, std::vector<bool>& value) const {
    switch (value.size()) {
        case 1:
            glUniform1i(glGetUniformLocation(id, name.c_str()), (int)value[0]);
            break;
        case 2:
            glUniform2i(glGetUniformLocation(id, name.c_str()), (int)value[0], (int)value[1]);
            break;
        case 3:
            glUniform3i(glGetUniformLocation(id, name.c_str()), (int)value[0], (int)value[1], (int)value[2]);
            break;
        case 4:
        default:
            glUniform4i(glGetUniformLocation(id, name.c_str()), (int)value[0], (int)value[1], (int)value[2], (int)value[3]);
            break;
    }
}

void Shader::setInt(const std::string& name, int value) const {
    glUniform1i(glGetUniformLocation(id, name.c_str()), value);
}

void Shader::setInt(const std::string& name, std::vector<int>& value) const {
    switch (value.size()) {
        case 1:
            glUniform1i(glGetUniformLocation(id, name.c_str()), value[0]);
            break;
        case 2:
            glUniform2i(glGetUniformLocation(id, name.c_str()), value[0], value[1]);
            break;
        case 3:
            glUniform3i(glGetUniformLocation(id, name.c_str()), value[0], value[1], value[2]);
            break;
        case 4:
        default:
            glUniform4i(glGetUniformLocation(id, name.c_str()), value[0], value[1], value[2], value[3]);
            break;
    }
}

void Shader::setUnsignedInt(const std::string& name, unsigned int value) const {
    glUniform1ui(glGetUniformLocation(id, name.c_str()), value);
}

void Shader::setUnsignedInt(const std::string& name, std::vector<unsigned int>& value) const {
    switch (value.size()) {
        case 1:
            glUniform1ui(glGetUniformLocation(id, name.c_str()), value[0]);
            break;
        case 2:
            glUniform2ui(glGetUniformLocation(id, name.c_str()), value[0], value[1]);
            break;
        case 3:
            glUniform3ui(glGetUniformLocation(id, name.c_str()), value[0], value[1], value[2]);
            break;
        case 4:
        default:
            glUniform4ui(glGetUniformLocation(id, name.c_str()), value[0], value[1], value[2], value[3]);
            break;
    }
}

void Shader::setFloat(const std::string& name, float value) const {
    glUniform1f(glGetUniformLocation(id, name.c_str()), value);
}

void Shader::setFloat(const std::string& name, std::vector<float>& value) const {
    switch (value.size()) {
        case 1:
            glUniform1f(glGetUniformLocation(id, name.c_str()), value[0]);
            break;
        case 2:
            glUniform2f(glGetUniformLocation(id, name.c_str()), value[0], value[1]);
            break;
        case 3:
            glUniform3f(glGetUniformLocation(id, name.c_str()), value[0], value[1], value[2]);
            break;
        case 4:
        default:
            glUniform4f(glGetUniformLocation(id, name.c_str()), value[0], value[1], value[2], value[3]);
            break;
    }
}

// square
void Shader::setMat2(const std::string& name, const glm::mat2& value) const {
    glUniformMatrix2fv(glGetUniformLocation(id, name.c_str()),
                       1, GL_FALSE, glm::value_ptr(value));
}

void Shader::setMat3(const std::string& name, const glm::mat3& value) const {
    glUniformMatrix3fv(glGetUniformLocation(id, name.c_str()),
                       1, GL_FALSE, glm::value_ptr(value));
}

void Shader::setMat4(const std::string& name, const glm::mat4& value) const {
    glUniformMatrix4fv(glGetUniformLocation(id, name.c_str()),
                       1, GL_FALSE, glm::value_ptr(value));
}

// rectangular
void Shader::setMat2x3(const std::string& name, const glm::mat2x3& value) const {
    glUniformMatrix2x3fv(glGetUniformLocation(id, name.c_str()),
                         1, GL_FALSE, glm::value_ptr(value));
}

void Shader::setMat2x4(const std::string& name, const glm::mat2x4& value) const {
    glUniformMatrix2x4fv(glGetUniformLocation(id, name.c_str()),
                         1, GL_FALSE, glm::value_ptr(value));
}

void Shader::setMat3x2(const std::string& name, const glm::mat3x2& value) const {
    glUniformMatrix3x2fv(glGetUniformLocation(id, name.c_str()),
                         1, GL_FALSE, glm::value_ptr(value));
}

void Shader::setMat3x4(const std::string& name, const glm::mat3x4& value) const {
    glUniformMatrix3x4fv(glGetUniformLocation(id, name.c_str()),
                         1, GL_FALSE, glm::value_ptr(value));
}

void Shader::setMat4x2(const std::string& name, const glm::mat4x2& value) const {
    glUniformMatrix4x2fv(glGetUniformLocation(id, name.c_str()),
                         1, GL_FALSE, glm::value_ptr(value));
}

void Shader::setMat4x3(const std::string& name, const glm::mat4x3& value) const {
    glUniformMatrix4x3fv(glGetUniformLocation(id, name.c_str()),
                         1, GL_FALSE, glm::value_ptr(value));
}

};
