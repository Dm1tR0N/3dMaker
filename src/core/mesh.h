#pragma once

#include <glm/glm.hpp>
#include <glm/gtc/quaternion.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <memory>

/**
 * @struct Vertex
 * @brief Структура вершины меша
 */
struct Vertex {
    glm::vec3 position;    ///< Позиция в локальных координатах
    glm::vec3 normal;      ///< Нормаль для освещения
    glm::vec2 texCoord;    ///< Координаты текстуры (для будущего)
};

/**
 * @class Mesh
 * @brief Геометрические данные объекта
 * 
 * Хранит вершины, индексы и управляет буферами OpenGL (VAO, VBO, EBO).
 * Поддерживает рендеринг меша через OpenGL.
 */
class Mesh {
public:
    /**
     * Конструктор по умолчанию
     * Создает пустой меш без буферов
     */
    Mesh();
    
    /**
     * Конструктор с данными
     * @param vertices вектор вершин
     * @param indices вектор индексов треугольников
     */
    Mesh(const std::vector<Vertex>& vertices, const std::vector<unsigned int>& indices);
    
    /**
     * Деструктор
     * Освобождает OpenGL буферы
     */
    ~Mesh();
    
    // ========== Инициализация и очистка ==========
    
    /**
     * Инициализировать буферы OpenGL
     * Загружает вершины и индексы в GPU
     */
    void initialize();
    
    /**
     * Очистить буферы OpenGL
     * Удаляет VAO, VBO, EBO из GPU памяти
     */
    void cleanup();
    
    /**
     * Проверить, инициализирован ли меш
     * @return true если буферы загружены в GPU
     */
    bool isInitialized() const { return vao_ != 0; }
    
    // ========== Доступ к данным ==========
    
    /**
     * Получить вершины меша
     * @return const std::vector<Vertex>&
     */
    const std::vector<Vertex>& getVertices() const { return vertices_; }
    
    /**
     * Получить индексы меша
     * @return const std::vector<unsigned int>&
     */
    const std::vector<unsigned int>& getIndices() const { return indices_; }
    
    /**
     * Получить количество вершин
     * @return size_t количество вершин
     */
    size_t getVertexCount() const { return vertices_.size(); }
    
    /**
     * Получить количество индексов (треугольники = count / 3)
     * @return size_t количество индексов
     */
    size_t getIndexCount() const { return indices_.size(); }
    
    // ========== Рендеринг ==========
    
    /**
     * Отрендерить меш
     * Биндит VAO и вызывает glDrawElements
     * Предполагается, что шейдер уже активирован
     */
    void render() const;
    
    // ========== Геометрические операции ==========
    
    /**
     * Пересчитать нормали меша
     * Вычисляет нормали вершин на основе соседних граней
     */
    void computeNormals();
    
    /**
     * Получить AABB (axis-aligned bounding box) меша
     * @param outMin минимальная точка
     * @param outMax максимальная точка
     */
    void getBoundingBox(glm::vec3& outMin, glm::vec3& outMax) const;

private:
    // Данные меша
    std::vector<Vertex> vertices_;           ///< Вершины
    std::vector<unsigned int> indices_;      ///< Индексы
    
    // OpenGL буферы
    unsigned int vao_;                       ///< Vertex Array Object
    unsigned int vbo_;                       ///< Vertex Buffer Object
    unsigned int ebo_;                       ///< Element Buffer Object
    
    // Кэш для оптимизации
    mutable glm::vec3 aabb_min_;
    mutable glm::vec3 aabb_max_;
    mutable bool aabb_dirty_;
};
