

using namespace std;

#include "shader.hpp"

namespace shader {

Shader::Shader(const string& vertexPath, const string& fragPath) {
    id = createShaderProgram(vertexPath, fragPath);
    cout << "shader prog ready, vert: " << vertexPath << " frag: " << fragPath << endl;
}


string Shader::readFile(const string& path)
{
    ifstream file(path);

    if (!file) {
        throw runtime_error("Failed to open file: " + path);
    }

    ostringstream contents;
    contents << file.rdbuf();

    return contents.str();
}


unsigned int Shader::loadCompileShader(GLenum type, const string& source) {
    unsigned int shader;
    shader = glCreateShader(type);
    const char* sourceChars = source.c_str();

    glShaderSource(shader, 1, &sourceChars, NULL);
    glCompileShader(shader);

    int  success;
    char infoLog[512];
    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
    if(!success)
    {
        glGetShaderInfoLog(shader, 512, NULL, infoLog); 
        cout << "ERROR::SHADER::VERTEX::COMPILATION_FAILED\n" << infoLog << endl;
    }

    return shader;
}

unsigned int Shader::assembleShader(unsigned int vertex, unsigned int fragment) {
    unsigned int shaderProgram;
    shaderProgram = glCreateProgram();
    glAttachShader(shaderProgram, vertex);
    glAttachShader(shaderProgram, fragment);
    glLinkProgram(shaderProgram);
    int  success;
    char infoLog[512];
    glGetProgramiv(shaderProgram, GL_LINK_STATUS, &success);
    if(!success) {
        glGetProgramInfoLog(shaderProgram, 512, NULL, infoLog);
        cout << "ERROR::SHADER::LINK_FAILED\n" << infoLog << endl;
    }

    glDeleteShader(vertex);
    glDeleteShader(fragment);

    return shaderProgram;
}

unsigned int Shader::createShaderProgram(const string& vertexPath, const string& fragPath) {
    string vertexSource = readFile(vertexPath);
    string fragSource = readFile(fragPath);
    unsigned int vertexShader = loadCompileShader(GL_VERTEX_SHADER, vertexSource);
    unsigned int fragShader = loadCompileShader(GL_FRAGMENT_SHADER, fragSource);
    unsigned int shaderProgram = assembleShader(vertexShader, fragShader);
    return shaderProgram;
}

void Shader::activate() {
    glUseProgram(id);
}

void Shader::setBool(const string& name, bool value) const {
    glUniform1i(glGetUniformLocation(id, name.c_str()), (int)value);
}

void Shader::setBool(const string& name, vector<bool>& value) const {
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

void Shader::setInt(const string& name, int value) const {
    glUniform1i(glGetUniformLocation(id, name.c_str()), value);
}

void Shader::setInt(const string& name, vector<int>& value) const {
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

void Shader::setUnsignedInt(const string& name, unsigned int value) const {
    glUniform1ui(glGetUniformLocation(id, name.c_str()), value);
}

void Shader::setUnsignedInt(const string& name, vector<unsigned int>& value) const {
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

void Shader::setFloat(const string& name, float value) const {
    glUniform1f(glGetUniformLocation(id, name.c_str()), value);
}

void Shader::setFloat(const string& name, vector<float>& value) const {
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
void Shader::setMat2(const string& name, const glm::mat2& value) const {
    glUniformMatrix2fv(glGetUniformLocation(id, name.c_str()),
                       1, GL_FALSE, glm::value_ptr(value));
}

void Shader::setMat3(const string& name, const glm::mat3& value) const {
    glUniformMatrix3fv(glGetUniformLocation(id, name.c_str()),
                       1, GL_FALSE, glm::value_ptr(value));
}

void Shader::setMat4(const string& name, const glm::mat4& value) const {
    glUniformMatrix4fv(glGetUniformLocation(id, name.c_str()),
                       1, GL_FALSE, glm::value_ptr(value));
}

// rectangular
void Shader::setMat2x3(const string& name, const glm::mat2x3& value) const {
    glUniformMatrix2x3fv(glGetUniformLocation(id, name.c_str()),
                         1, GL_FALSE, glm::value_ptr(value));
}

void Shader::setMat2x4(const string& name, const glm::mat2x4& value) const {
    glUniformMatrix2x4fv(glGetUniformLocation(id, name.c_str()),
                         1, GL_FALSE, glm::value_ptr(value));
}

void Shader::setMat3x2(const string& name, const glm::mat3x2& value) const {
    glUniformMatrix3x2fv(glGetUniformLocation(id, name.c_str()),
                         1, GL_FALSE, glm::value_ptr(value));
}

void Shader::setMat3x4(const string& name, const glm::mat3x4& value) const {
    glUniformMatrix3x4fv(glGetUniformLocation(id, name.c_str()),
                         1, GL_FALSE, glm::value_ptr(value));
}

void Shader::setMat4x2(const string& name, const glm::mat4x2& value) const {
    glUniformMatrix4x2fv(glGetUniformLocation(id, name.c_str()),
                         1, GL_FALSE, glm::value_ptr(value));
}

void Shader::setMat4x3(const string& name, const glm::mat4x3& value) const {
    glUniformMatrix4x3fv(glGetUniformLocation(id, name.c_str()),
                         1, GL_FALSE, glm::value_ptr(value));
}

};
