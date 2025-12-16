#pragma once

#include "shader.h"
#include "../core/scene_graph.h"
#include "../core/camera.h"
#include <glm/glm.hpp>
#include <memory>

/**
 * @class Renderer
 * @brief Система рендеринга сцены
 * 
 * Управляет состоянием OpenGL, шейдерами и отрисовкой объектов.
 */
class Renderer {
public:
    /**
     * Конструктор
     */
    Renderer();
    
    /**
     * Деструктор
     */
    ~Renderer();
    
    // ========== Инициализация ==========
    
    /**
     * Инициализировать рендерер
     * Компилирует шейдеры, настраивает состояние OpenGL
     * @param windowWidth ширина окна
     * @param windowHeight высота окна
     * @return true если инициализация успешна
     */
    bool initialize(int windowWidth, int windowHeight);
    
    /**
     * Очистить ресурсы
     */
    void cleanup();
    
    // ========== Рендеринг ==========
    
    /**
     * Начать новый frame
     * Очищает буферы и устанавливает состояние по умолчанию
     */
    void beginFrame();
    
    /**
     * Закончить frame и переключить буферы
     */
    void endFrame();
    
    /**
     * Отрендерить сцену
     * @param sceneGraph сцена для рендеринга
     * @param camera камера для просмотра
     */
    void renderScene(SceneGraph& sceneGraph, const Camera& camera);
    
    /**
     * Отрендерить отдельный объект
     * @param object объект для рендеринга
     * @param viewMatrix матрица вида (из камеры)
     * @param projectionMatrix матрица проекции (из камеры)
     */
    void renderObject(const std::shared_ptr<SceneObject>& object, 
                     const glm::mat4& viewMatrix,
                     const glm::mat4& projectionMatrix);
    
    // ========== Параметры ==========
    
    /**
     * Установить цвет очистки (background color)
     * @param color RGB цвет (0.0 - 1.0)
     */
    void setClearColor(const glm::vec3& color);
    
    /**
     * Установить размер viewport
     * Вызывается при изменении размера окна
     * @param width новая ширина
     * @param height новая высота
     */
    void setViewportSize(int width, int height);
    
    /**
     * Включить/отключить wireframe режим
     * @param enabled если true, рисуется только сетка
     */
    void setWireframeMode(bool enabled);
    
    /**
     * Проверить wireframe режим
     * @return true если включен
     */
    bool isWireframeModeEnabled() const { return wireframe_mode_; }
    
    // ========== Getters ==========
    
    /**
     * Получить основной шейдер
     * @return const Shader& основной шейдер
     */
    const Shader& getDefaultShader() const { return default_shader_; }
    
    /**
     * Получить ширину viewport
     * @return int ширина
     */
    int getViewportWidth() const { return viewport_width_; }
    
    /**
     * Получить высоту viewport
     * @return int высота
     */
    int getViewportHeight() const { return viewport_height_; }

private:
    // Шейдеры
    Shader default_shader_;                  ///< Основной шейдер для объектов
    
    // Параметры viewport
    int viewport_width_;
    int viewport_height_;
    
    // Состояние
    glm::vec3 clear_color_;
    bool wireframe_mode_;
    
    /**
     * Инициализировать шейдеры
     * @return true если успешно инициализированы
     */
    bool initializeShaders();
};
