#include "../graphics/shader.h"
#include <fstream>
#include <sstream>
#include <iostream>
#include <glad/glad.h>

Shader::Shader()
    : program_id_(0) {
}

Shader::Shader(const std::string& vertexPath, const std::string& fragmentPath)
    : program_id_(0) {
    loadFromFile(vertexPath, fragmentPath);
}

Shader::~Shader() {
    if (program_id_ != 0) {
        glDeleteProgram(program_id_);
    }
}

bool Shader::loadFromFile(const std::string& vertexPath, const std::string& fragmentPath) {
    // Читаем файлы шейдеров
    std::string vertexCode, fragmentCode;
    
    try {
        std::ifstream vShaderFile(vertexPath);
        if (!vShaderFile.is_open()) {
            std::cerr << "Cannot open vertex shader file: " << vertexPath << std::endl;
            return false;
        }
        
        std::stringstream vShaderStream;
        vShaderStream << vShaderFile.rdbuf();
        vertexCode = vShaderStream.str();
        
        std::ifstream fShaderFile(fragmentPath);
        if (!fShaderFile.is_open()) {
            std::cerr << "Cannot open fragment shader file: " << fragmentPath << std::endl;
            return false;
        }
        
        std::stringstream fShaderStream;
        fShaderStream << fShaderFile.rdbuf();
        fragmentCode = fShaderStream.str();
    }
    catch (std::ifstream::failure& e) {
        std::cerr << "Exception reading shader files: " << e.what() << std::endl;
        return false;
    }
    
    return loadFromSource(vertexCode, fragmentCode);
}

bool Shader::loadFromSource(const std::string& vertexSource, const std::string& fragmentSource) {
    const char* vShaderCode = vertexSource.c_str();
    const char* fShaderCode = fragmentSource.c_str();
    
    // Компилируем vertex шейдер
    unsigned int vertex = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vertex, 1, &vShaderCode, nullptr);
    glCompileShader(vertex);
    
    // Проверяем ошибки компиляции vertex шейдера
    int success;
    char infoLog[512];
    glGetShaderiv(vertex, GL_COMPILE_STATUS, &success);
    if (!success) {
        glGetShaderInfoLog(vertex, 512, nullptr, infoLog);
        std::cerr << "Vertex shader compilation failed:\n" << infoLog << std::endl;
        glDeleteShader(vertex);
        return false;
    }
    
    // Компилируем fragment шейдер
    unsigned int fragment = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragment, 1, &fShaderCode, nullptr);
    glCompileShader(fragment);
    
    // Проверяем ошибки компиляции fragment шейдера
    glGetShaderiv(fragment, GL_COMPILE_STATUS, &success);
    if (!success) {
        glGetShaderInfoLog(fragment, 512, nullptr, infoLog);
        std::cerr << "Fragment shader compilation failed:\n" << infoLog << std::endl;
        glDeleteShader(vertex);
        glDeleteShader(fragment);
        return false;
    }
    
    // Линкуем программу
    program_id_ = glCreateProgram();
    glAttachShader(program_id_, vertex);
    glAttachShader(program_id_, fragment);
    glLinkProgram(program_id_);
    
    // Проверяем ошибки линкования
    glGetProgramiv(program_id_, GL_LINK_STATUS, &success);
    if (!success) {
        glGetProgramInfoLog(program_id_, 512, nullptr, infoLog);
        std::cerr << "Shader program linking failed:\n" << infoLog << std::endl;
        glDeleteShader(vertex);
        glDeleteShader(fragment);
        glDeleteProgram(program_id_);
        program_id_ = 0;
        return false;
    }
    
    // Удаляем шейдеры (они уже в программе)
    glDeleteShader(vertex);
    glDeleteShader(fragment);
    
    return true;
}

void Shader::use() const {
    glUseProgram(program_id_);
}

void Shader::setInt(const std::string& name, int value) {
    glUniform1i(getUniformLocation(name), value);
}

void Shader::setFloat(const std::string& name, float value) {
    glUniform1f(getUniformLocation(name), value);
}

void Shader::setVec2(const std::string& name, const glm::vec2& value) {
    glUniform2fv(getUniformLocation(name), 1, &value[0]);
}

void Shader::setVec3(const std::string& name, const glm::vec3& value) {
    glUniform3fv(getUniformLocation(name), 1, &value[0]);
}

void Shader::setVec4(const std::string& name, const glm::vec4& value) {
    glUniform4fv(getUniformLocation(name), 1, &value[0]);
}

void Shader::setMat2(const std::string& name, const glm::mat2& matrix) {
    glUniformMatrix2fv(getUniformLocation(name), 1, GL_FALSE, &matrix[0][0]);
}

void Shader::setMat3(const std::string& name, const glm::mat3& matrix) {
    glUniformMatrix3fv(getUniformLocation(name), 1, GL_FALSE, &matrix[0][0]);
}

void Shader::setMat4(const std::string& name, const glm::mat4& matrix) {
    glUniformMatrix4fv(getUniformLocation(name), 1, GL_FALSE, &matrix[0][0]);
}

int Shader::getUniformLocation(const std::string& name) {
    if (uniform_cache_.find(name) != uniform_cache_.end()) {
        return uniform_cache_[name];
    }
    
    int location = glGetUniformLocation(program_id_, name.c_str());
    uniform_cache_[name] = location;
    
    if (location == -1) {
        std::cerr << "Uniform '" << name << "' not found in shader program" << std::endl;
    }
    
    return location;
}
