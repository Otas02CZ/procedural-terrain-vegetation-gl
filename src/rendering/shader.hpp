// FILE: shader.hpp
// PROJECT: Modelling and visualization of terrain with vegetation in OpenGL
// AUTHOR: Otakar Kočí <xkocio00@stud.fit.vutbr.cz>
// DATE: 2026
// NOTE: Represents single shader program, loading, compilation, uniforms ...

#pragma once

#include <iostream>
#include <SDL3/SDL.h>
#include <glad/gl.h>
#include <fstream>
#include <sstream>
#include <string>
#include <stdexcept>
#include <vector>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

namespace rendering {

class Shader {
    public:
        unsigned int id;

        // paths are relative to res/shaders
        Shader(const std::string& vertexPath, const std::string& fragPath);
        // with tessellation
        Shader(const std::string& vertexPath, const std::string& controlPath, const std::string& evalPath, const std::string& fragPath);
        ~Shader();
        Shader(const Shader&) = delete;
        Shader& operator=(const Shader&) = delete;

        void activate();

        void setBool(const std::string& name, bool value) const;
        void setBool(const std::string& name, std::vector<bool>& value) const;
        void setInt(const std::string& name, int value) const;
        void setInt(const std::string& name, std::vector<int>& value) const;
        void setUnsignedInt(const std::string& name, unsigned int value) const;
        void setUnsignedInt(const std::string& name, std::vector<unsigned int>& value) const;
        void setFloat(const std::string& name, float value) const;
        void setFloat(const std::string& name, std::vector<float>& value) const;

        void setMat2(const std::string& name, const glm::mat2& value) const;
        void setMat3(const std::string& name, const glm::mat3& value) const;
        void setMat4(const std::string& name, const glm::mat4& value) const;

        void setMat2x3(const std::string& name, const glm::mat2x3& value) const;
        void setMat2x4(const std::string& name, const glm::mat2x4& value) const;
        void setMat3x2(const std::string& name, const glm::mat3x2& value) const;
        void setMat3x4(const std::string& name, const glm::mat3x4& value) const;
        void setMat4x2(const std::string& name, const glm::mat4x2& value) const;
        void setMat4x3(const std::string& name, const glm::mat4x3& value) const;

    private:
        std::string readFile(const std::string& path);
        unsigned int loadCompileShader(GLenum type, const std::string& path);
        unsigned int assembleShader(const std::vector<unsigned int>& shaders);
};

}
