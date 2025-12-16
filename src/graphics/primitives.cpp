#include "../graphics/primitives.h"
#include <glm/glm.hpp>
#include <vector>
#include <cmath>

namespace Primitives {

std::shared_ptr<Mesh> createCube(float size) {
    float half = size / 2.0f;
    
    std::vector<Vertex> vertices = {
        // Front face
        {{-half, -half, half}, {0, 0, 1}, {0, 0}},
        {{half, -half, half}, {0, 0, 1}, {1, 0}},
        {{half, half, half}, {0, 0, 1}, {1, 1}},
        {{-half, half, half}, {0, 0, 1}, {0, 1}},
        
        // Back face
        {{half, -half, -half}, {0, 0, -1}, {0, 0}},
        {{-half, -half, -half}, {0, 0, -1}, {1, 0}},
        {{-half, half, -half}, {0, 0, -1}, {1, 1}},
        {{half, half, -half}, {0, 0, -1}, {0, 1}},
        
        // Left face
        {{-half, -half, -half}, {-1, 0, 0}, {0, 0}},
        {{-half, -half, half}, {-1, 0, 0}, {1, 0}},
        {{-half, half, half}, {-1, 0, 0}, {1, 1}},
        {{-half, half, -half}, {-1, 0, 0}, {0, 1}},
        
        // Right face
        {{half, -half, half}, {1, 0, 0}, {0, 0}},
        {{half, -half, -half}, {1, 0, 0}, {1, 0}},
        {{half, half, -half}, {1, 0, 0}, {1, 1}},
        {{half, half, half}, {1, 0, 0}, {0, 1}},
        
        // Top face
        {{-half, half, half}, {0, 1, 0}, {0, 0}},
        {{half, half, half}, {0, 1, 0}, {1, 0}},
        {{half, half, -half}, {0, 1, 0}, {1, 1}},
        {{-half, half, -half}, {0, 1, 0}, {0, 1}},
        
        // Bottom face
        {{-half, -half, -half}, {0, -1, 0}, {0, 0}},
        {{half, -half, -half}, {0, -1, 0}, {1, 0}},
        {{half, -half, half}, {0, -1, 0}, {1, 1}},
        {{-half, -half, half}, {0, -1, 0}, {0, 1}},
    };
    
    std::vector<unsigned int> indices = {
        0, 1, 2, 2, 3, 0,    // Front
        4, 5, 6, 6, 7, 4,    // Back
        8, 9, 10, 10, 11, 8, // Left
        12, 13, 14, 14, 15, 12, // Right
        16, 17, 18, 18, 19, 16, // Top
        20, 21, 22, 22, 23, 20, // Bottom
    };
    
    auto mesh = std::make_shared<Mesh>(vertices, indices);
    mesh->initialize();
    return mesh;
}

std::shared_ptr<Mesh> createSphere(float radius, int subdivisions) {
    std::vector<Vertex> vertices;
    std::vector<unsigned int> indices;
    
    // Используем икосфера алгоритм
    const float t = (1.0f + std::sqrt(5.0f)) / 2.0f;
    
    // Начальные вершины икосаэдра
    std::vector<glm::vec3> positions = {
        {-1, t, -1}, {1, t, -1}, {-1, t, 1}, {1, t, 1},
        {-1, -t, -1}, {1, -t, -1}, {-1, -t, 1}, {1, -t, 1},
        {-t, -1, 1}, {t, -1, 1}, {-t, 1, 1}, {t, 1, 1},
        {-t, -1, -1}, {t, -1, -1}, {-t, 1, -1}, {t, 1, -1},
        {-1, -1, -t}, {1, -1, -t}, {-1, 1, -t}, {1, 1, -t},
    };
    
    // Нормализуем и масштабируем
    for (auto& pos : positions) {
        pos = glm::normalize(pos) * radius;
    }
    
    // Начальные треугольники икосаэдра
    std::vector<glm::ivec3> triangles = {
        {0, 11, 5}, {0, 5, 1}, {0, 1, 7}, {0, 7, 10}, {0, 10, 11},
        {1, 5, 13}, {5, 11, 13}, {11, 10, 13}, {10, 7, 13}, {7, 1, 13},
        {4, 8, 10}, {4, 14, 2}, {4, 2, 8}, {8, 2, 9}, {8, 9, 6},
        {9, 2, 11}, {9, 11, 15}, {11, 14, 15}, {2, 14, 11}, {14, 10, 4},
        {14, 4, 2}, {16, 6, 12}, {12, 6, 17}, {6, 9, 17}, {9, 15, 17},
        {15, 19, 17}, {19, 13, 17}, {13, 16, 17}, {16, 4, 12}, {12, 4, 6},
        {6, 4, 8}, {16, 12, 3}, {3, 12, 19}, {3, 19, 18}, {3, 18, 15},
        {3, 15, 9}, {3, 9, 5}, {3, 5, 1}, {3, 1, 18}, {18, 1, 14},
        {18, 14, 19}, {19, 14, 13}, {18, 19, 15},
    };
    
    // Добавляем вершины
    for (const auto& pos : positions) {
        vertices.push_back({pos, glm::normalize(pos), {0, 0}});
    }
    
    // Добавляем индексы
    for (const auto& tri : triangles) {
        indices.push_back(tri.x);
        indices.push_back(tri.y);
        indices.push_back(tri.z);
    }
    
    auto mesh = std::make_shared<Mesh>(vertices, indices);
    mesh->initialize();
    return mesh;
}

std::shared_ptr<Mesh> createPlane(float width, float height, int widthSegments, int heightSegments) {
    std::vector<Vertex> vertices;
    std::vector<unsigned int> indices;
    
    float halfWidth = width / 2.0f;
    float halfHeight = height / 2.0f;
    
    float segmentWidth = width / widthSegments;
    float segmentHeight = height / heightSegments;
    
    // Генерируем вершины
    for (int y = 0; y <= heightSegments; ++y) {
        for (int x = 0; x <= widthSegments; ++x) {
            float posX = -halfWidth + x * segmentWidth;
            float posY = halfHeight - y * segmentHeight;
            float texU = static_cast<float>(x) / widthSegments;
            float texV = static_cast<float>(y) / heightSegments;
            
            vertices.push_back({
                {posX, 0, posY},
                {0, 1, 0},
                {texU, texV}
            });
        }
    }
    
    // Генерируем индексы
    for (int y = 0; y < heightSegments; ++y) {
        for (int x = 0; x < widthSegments; ++x) {
            int a = y * (widthSegments + 1) + x;
            int b = a + 1;
            int c = a + (widthSegments + 1);
            int d = c + 1;
            
            indices.push_back(a);
            indices.push_back(c);
            indices.push_back(b);
            
            indices.push_back(b);
            indices.push_back(c);
            indices.push_back(d);
        }
    }
    
    auto mesh = std::make_shared<Mesh>(vertices, indices);
    mesh->initialize();
    return mesh;
}

std::shared_ptr<Mesh> createCylinder(float radiusTop, float radiusBottom, float height,
                                      int radialSegments, int heightSegments) {
    std::vector<Vertex> vertices;
    std::vector<unsigned int> indices;
    
    float halfHeight = height / 2.0f;
    
    // Вершины цилиндра
    for (int y = 0; y <= heightSegments; ++y) {
        float posY = halfHeight - (y / (float)heightSegments) * height;
        float radius = radiusBottom + (radiusTop - radiusBottom) * (y / (float)heightSegments);
        
        for (int x = 0; x < radialSegments; ++x) {
            float angle = (x / (float)radialSegments) * 2.0f * 3.14159265f;
            float posX = radius * std::cos(angle);
            float posZ = radius * std::sin(angle);
            
            glm::vec3 normal(std::cos(angle), 0, std::sin(angle));
            
            vertices.push_back({
                {posX, posY, posZ},
                normal,
                {x / (float)radialSegments, y / (float)heightSegments}
            });
        }
    }
    
    // Индексы боковой поверхности
    for (int y = 0; y < heightSegments; ++y) {
        for (int x = 0; x < radialSegments; ++x) {
            int a = y * radialSegments + x;
            int b = a + radialSegments;
            int c = (x + 1) % radialSegments + y * radialSegments;
            int d = (x + 1) % radialSegments + b;
            
            indices.push_back(a);
            indices.push_back(b);
            indices.push_back(c);
            
            indices.push_back(c);
            indices.push_back(b);
            indices.push_back(d);
        }
    }
    
    auto mesh = std::make_shared<Mesh>(vertices, indices);
    mesh->initialize();
    return mesh;
}

std::shared_ptr<Mesh> createCapsule(float radius, float height) {
    // Пока реализуем как цилиндр с полусферами (упрощенная версия)
    auto mesh = createCylinder(radius, radius, height - 2 * radius, 32, 1);
    return mesh;
}

}  // namespace Primitives
