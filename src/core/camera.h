#pragma once

#include <glm/glm.hpp>
#include "transform.h"
#include <memory>

/**
 * @class Camera
 * @brief Камера с поддержкой орбитального управления
 * 
 * Реализует орбитальную камеру, как в Blender:
 * - Middle Mouse: Orbit вокруг центра
 * - Right Mouse: Pan (смещение центра)
 * - Scroll: Zoom (изменение расстояния)
 */
class Camera {
public:
    /**
     * Конструктор
     * Инициализирует камеру со стандартными параметрами
     */
    Camera();
    
    ~Camera() = default;
    
    // ========== Матрицы ==========
    
    /**
     * Получить матрицу вида (View Matrix)
     * @return glm::mat4 матрица для шейдера
     */
    glm::mat4 getViewMatrix() const;
    
    /**
     * Получить матрицу проекции (Projection Matrix)
     * Используется перспективная проекция
     * @return glm::mat4 матрица для шейдера
     */
    glm::mat4 getProjectionMatrix() const;
    
    // ========== Параметры камеры ==========
    
    /**
     * Установить область видения (FOV)
     * @param fovDegrees угол в градусах
     */
    void setFieldOfView(float fovDegrees);
    
    /**
     * Получить FOV в градусах
     * @return float
     */
    float getFieldOfView() const { return fov_degrees_; }
    
    /**
     * Установить пропорцию сторон (aspect ratio)
     * Обычно ширина / высота
     * @param aspect пропорция
     */
    void setAspectRatio(float aspect) { aspect_ratio_ = aspect; }
    
    /**
     * Установить расстояния отсечения (near/far planes)
     * @param nearPlane расстояние до ближней плоскости
     * @param farPlane расстояние до дальней плоскости
     */
    void setClipPlanes(float nearPlane, float farPlane);
    
    // ========== Позиционирование ==========
    
    /**
     * Получить позицию камеры в мировых координатах
     * @return glm::vec3
     */
    glm::vec3 getPosition() const;
    
    /**
     * Получить точку, вокруг которой вращается камера
     * @return glm::vec3
     */
    glm::vec3 getTarget() const { return target_; }
    
    /**
     * Установить целевую точку (center of orbit)
     * @param target новая целевая точка
     */
    void setTarget(const glm::vec3& target) { target_ = target; }
    
    /**
     * Получить расстояние камеры от центра вращения
     * @return float расстояние
     */
    float getDistance() const { return distance_; }
    
    /**
     * Установить расстояние камеры от центра
     * @param distance новое расстояние (автоматически ограничивается)
     */
    void setDistance(float distance);
    
    // ========== Управление (от Input Manager) ==========
    
    /**
     * Применить орбитальное вращение (Middle Mouse Drag)
     * @param deltaMouseX изменение координаты X мыши в пикселях
     * @param deltaMouseY изменение координаты Y мыши в пикселях
     * @param sensitivity чувствительность мыши (по умолчанию 0.01)
     */
    void orbit(float deltaMouseX, float deltaMouseY, float sensitivity = 0.01f);
    
    /**
     * Применить панорамирование (Right Mouse Drag)
     * @param deltaMouseX изменение координаты X мыши
     * @param deltaMouseY изменение координаты Y мыши
     * @param sensitivity чувствительность (по умолчанию 0.01)
     */
    void pan(float deltaMouseX, float deltaMouseY, float sensitivity = 0.01f);
    
    /**
     * Применить зум (Scroll Wheel)
     * @param scrollDelta значение скролла (положительное = zoom in)
     * @param zoomFactor скорость зума (по умолчанию 0.1)
     */
    void zoom(float scrollDelta, float zoomFactor = 0.1f);
    
    // ========== Утилиты ==========
    
    /**
     * Получить направление вперед (forward vector)
     * @return glm::vec3 нормализованный вектор
     */
    glm::vec3 getForward() const;
    
    /**
     * Получить направление вверх (up vector)
     * @return glm::vec3 нормализованный вектор
     */
    glm::vec3 getUp() const { return glm::vec3(0.0f, 1.0f, 0.0f); }
    
    /**
     * Получить направление вправо (right vector)
     * @return glm::vec3 нормализованный вектор
     */
    glm::vec3 getRight() const;
    
    /**
     * Fokus на объект (фокусировка)
     * Устанавливает target на центр объекта и подходящее расстояние
     * @param center центр объекта
     * @param radius радиус для подходящего расстояния
     */
    void focusOn(const glm::vec3& center, float radius = 1.0f);

private:
    // Орбитальные параметры
    glm::vec3 target_;                       ///< Центр вращения
    float distance_;                         ///< Расстояние от центра
    float pitch_;                            ///< Угол вверх-вниз (в градусах)
    float yaw_;                              ///< Угол влево-вправо (в градусах)
    
    // Параметры проекции
    float fov_degrees_;                      ///< Угол видения (в градусах)
    float aspect_ratio_;                     ///< Пропорция сторон (width/height)
    float near_plane_;                       ///< Ближняя плоскость отсечения
    float far_plane_;                        ///< Дальняя плоскость отсечения
    
    // Ограничения
    static constexpr float MIN_DISTANCE = 0.1f;
    static constexpr float MAX_DISTANCE = 500.0f;
    static constexpr float MIN_PITCH = -89.0f;
    static constexpr float MAX_PITCH = 89.0f;
    
    /**
     * Пересчитать позицию камеры на основе pitch и yaw
     */
    void updatePosition();
};
