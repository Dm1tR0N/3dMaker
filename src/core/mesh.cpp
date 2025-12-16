#include "mesh.h"
#include <glad/glad.h>
#include <iostream>
#include <glm/glm.hpp>
#include <algorithm>

Mesh::Mesh()
    : vao_(0), vbo_(0), ebo_(0), aabb_dirty_(true) {
}

Mesh::Mesh(const std::vector<Vertex>& vertices, const std::vector<unsigned int>& indices)
    : vertices_(vertices), indices_(indices), vao_(0), vbo_(0), ebo_(0), aabb_dirty_(true) {
    initialize();
}

Mesh::~Mesh() {
    cleanup();
}

void Mesh::initialize() {
    if (vertices_.empty() || indices_.empty()) {
        std::cerr << "Cannot initialize mesh: empty vertices or indices" << std::endl;
        return;
    }
    
    // Генерируем VAO, VBO, EBO
    glGenVertexArrays(1, &vao_);
    glGenBuffers(1, &vbo_);
    glGenBuffers(1, &ebo_);
    
    // Биндим VAO
    glBindVertexArray(vao_);
    
    // Заполняем VBO
    glBindBuffer(GL_ARRAY_BUFFER, vbo_);
    glBufferData(GL_ARRAY_BUFFER, vertices_.size() * sizeof(Vertex), vertices_.data(), GL_STATIC_DRAW);
    
    // Заполняем EBO
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo_);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices_.size() * sizeof(unsigned int), indices_.data(), GL_STATIC_DRAW);
    
    // Устанавливаем vertex attributes
    // Position (location 0)
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, position));
    glEnableVertexAttribArray(0);
    
    // Normal (location 1)
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, normal));
    glEnableVertexAttribArray(1);
    
    // TexCoord (location 2)
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, texCoord));
    glEnableVertexAttribArray(2);
    
    // Разбиндим
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);
}

void Mesh::cleanup() {
    if (vao_ != 0) {
        glDeleteVertexArrays(1, &vao_);
        vao_ = 0;
    }
    if (vbo_ != 0) {
        glDeleteBuffers(1, &vbo_);
        vbo_ = 0;
    }
    if (ebo_ != 0) {
        glDeleteBuffers(1, &ebo_);
        ebo_ = 0;
    }
}

void Mesh::render() const {
    if (!isInitialized()) {
        std::cerr << "Cannot render uninitialized mesh" << std::endl;
        return;
    }
    
    glBindVertexArray(vao_);
    glDrawElements(GL_TRIANGLES, indices_.size(), GL_UNSIGNED_INT, 0);
    glBindVertexArray(0);
}

void Mesh::computeNormals() {
    // Инициализируем нормали в ноль
    for (auto& vertex : vertices_) {
        vertex.normal = glm::vec3(0.0f);
    }
    
    // Суммируем нормали от соседних треугольников
    for (size_t i = 0; i < indices_.size(); i += 3) {
        unsigned int i0 = indices_[i];
        unsigned int i1 = indices_[i + 1];
        unsigned int i2 = indices_[i + 2];
        
        glm::vec3& v0 = vertices_[i0].position;
        glm::vec3& v1 = vertices_[i1].position;
        glm::vec3& v2 = vertices_[i2].position;
        
        // Вычисляем нормаль грани
        glm::vec3 edge1 = v1 - v0;
        glm::vec3 edge2 = v2 - v0;
        glm::vec3 faceNormal = glm::normalize(glm::cross(edge1, edge2));
        
        // Добавляем к нормалям вершин
        vertices_[i0].normal += faceNormal;
        vertices_[i1].normal += faceNormal;
        vertices_[i2].normal += faceNormal;
    }
    
    // Нормализуем нормали вершин
    for (auto& vertex : vertices_) {
        if (glm::length(vertex.normal) > 0.0f) {
            vertex.normal = glm::normalize(vertex.normal);
        }
    }
    
    aabb_dirty_ = true;
}

void Mesh::getBoundingBox(glm::vec3& outMin, glm::vec3& outMax) const {
    if (vertices_.empty()) {
        outMin = glm::vec3(0.0f);
        outMax = glm::vec3(0.0f);
        return;
    }
    
    if (aabb_dirty_) {
        aabb_min_ = vertices_[0].position;
        aabb_max_ = vertices_[0].position;
        
        for (const auto& vertex : vertices_) {
            aabb_min_ = glm::min(aabb_min_, vertex.position);
            aabb_max_ = glm::max(aabb_max_, vertex.position);
        }
        
        aabb_dirty_ = false;
    }
    
    outMin = aabb_min_;
    outMax = aabb_max_;
}
