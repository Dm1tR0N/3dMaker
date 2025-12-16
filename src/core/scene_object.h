#pragma once

#include <glm/glm.hpp>
#include "transform.h"
#include "mesh.h"
#include <string>
#include <memory>

/**
 * @class SceneObject
 * @brief Объект сцены (куб, сфера, и т.д.)
 * 
 * Содержит трансформацию, геометрию и свойства объекта.
 * Каждый объект имеет уникальный ID для отслеживания в сцене.
 */
class SceneObject {
public:
    /**
     * Конструктор
     * @param name имя объекта
     * @param mesh указатель на меш (может быть nullptr)
     */
    SceneObject(const std::string& name = "Object", std::shared_ptr<Mesh> mesh = nullptr);
    
    /**
     * Деструктор
     */
    ~SceneObject() = default;
    
    // ========== Основные свойства ==========
    
    /**
     * Получить уникальный ID объекта
     * @return int уникальный идентификатор
     */
    int getId() const { return id_; }
    
    /**
     * Установить имя объекта
     * @param name новое имя
     */
    void setName(const std::string& name) { name_ = name; }
    
    /**
     * Получить имя объекта
     * @return const std::string& имя
     */
    const std::string& getName() const { return name_; }
    
    /**
     * Установить видимость объекта
     * @param visible видима ли сейчас
     */
    void setVisible(bool visible) { visible_ = visible; }
    
    /**
     * Проверить видимость
     * @return true если объект видим
     */
    bool isVisible() const { return visible_; }
    
    // ========== Трансформация ==========
    
    /**
     * Получить трансформ объекта
     * @return Transform& ссылка на трансформ
     */
    Transform& getTransform() { return transform_; }
    
    /**
     * Получить трансформ объекта (const версия)
     * @return const Transform& константная ссылка
     */
    const Transform& getTransform() const { return transform_; }
    
    // ========== Геометрия ==========
    
    /**
     * Установить меш объекта
     * @param mesh новый меш
     */
    void setMesh(std::shared_ptr<Mesh> mesh) { mesh_ = mesh; }
    
    /**
     * Получить меш объекта
     * @return std::shared_ptr<Mesh> указатель на меш
     */
    std::shared_ptr<Mesh> getMesh() const { return mesh_; }
    
    /**
     * Проверить наличие меша
     * @return true если меш назначен
     */
    bool hasMesh() const { return mesh_ != nullptr; }
    
    // ========== Материальные свойства ==========
    
    /**
     * Установить цвет объекта
     * @param color RGB цвет (0-1 для каждого компонента)
     */
    void setColor(const glm::vec3& color) { color_ = color; }
    
    /**
     * Получить цвет объекта
     * @return const glm::vec3& цвет
     */
    const glm::vec3& getColor() const { return color_; }
    
    /**
     * Установить параметр шероховатости
     * @param roughness 0.0 (глянцевый) - 1.0 (матовый)
     */
    void setRoughness(float roughness) { roughness_ = glm::clamp(roughness, 0.0f, 1.0f); }
    
    /**
     * Получить параметр шероховатости
     * @return float текущее значение
     */
    float getRoughness() const { return roughness_; }
    
    // ========== Выделение ==========
    
    /**
     * Установить выделен ли объект
     * @param selected выделен ли
     */
    void setSelected(bool selected) { selected_ = selected; }
    
    /**
     * Проверить выделен ли объект
     * @return true если выделен
     */
    bool isSelected() const { return selected_; }

private:
    // Основные свойства
    int id_;                                 ///< Уникальный идентификатор
    std::string name_;                       ///< Имя объекта
    bool visible_;                           ///< Видимость
    bool selected_;                          ///< Выделен ли объект
    
    static int s_nextId;                     ///< Статический счетчик для уникальных ID
    
    // Трансформация и геометрия
    Transform transform_;                    ///< Система трансформации
    std::shared_ptr<Mesh> mesh_;            ///< Меш геометрии
    
    // Материальные свойства
    glm::vec3 color_;                        ///< Базовый цвет (RGB)
    float roughness_;                        ///< Шероховатость поверхности
};
