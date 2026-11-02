#pragma once

using namespace std;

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

namespace shader {

class Shader {
    public:
        unsigned int id;

        Shader(const string& vertexPath, const string& fragPath);

        void activate();

        void setBool(const string& name, bool value) const;
        void setBool(const string& name, vector<bool>& value) const;
        void setInt(const string& name, int value) const;
        void setInt(const string& name, vector<int>& value) const;
        void setUnsignedInt(const string& name, unsigned int value) const;
        void setUnsignedInt(const string& name, vector<unsigned int>& value) const;
        void setFloat(const string& name, float value) const;
        void setFloat(const string& name, vector<float>& value) const;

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
        string readFile(const string& path);
        unsigned int loadCompileShader(GLenum type, const string& source);
        unsigned int assembleShader(unsigned int vertex, unsigned int fragment);
        unsigned int createShaderProgram(const string& vertexPath, const string& fragPath);
};

};
