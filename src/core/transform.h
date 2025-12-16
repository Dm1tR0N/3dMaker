#pragma once

#include <glm/glm.hpp>
#include <glm/gtc/quaternion.hpp>
#include <glm/gtc/matrix_transform.hpp>

/**
 * @class Transform
 * @brief Система трансформации объектов (позиция, вращение, масштаб)
 * 
 * Хранит локальные трансформации объекта и может быть интегрирована в иерархию.
 * Использует кватернионы для представления вращения (избегаем gimbal lock).
 */
class Transform {
public:
    /**
     * Конструктор по умолчанию
     * Инициализирует: позицию (0,0,0), вращение (identity), масштаб (1,1,1)
     */
    Transform();
    
    ~Transform() = default;
    
    // ========== Матричные операции ==========
    
    /**
     * Получить локальную матрицу трансформации (TRS: Translate * Rotate * Scale)
     * @return glm::mat4 матрица трансформации
     */
    glm::mat4 getLocalMatrix() const;
    
    /**
     * Получить мировую матрицу (если есть родитель, умножается на его матрицу)
     * @return glm::mat4 мировая матрица трансформации
     */
    glm::mat4 getWorldMatrix() const;
    
    // ========== Позиция ==========
    
    /**
     * Установить локальную позицию
     * @param position новая позиция в локальных координатах
     */
    void setPosition(const glm::vec3& position);
    
    /**
     * Получить локальную позицию
     * @return const glm::vec3& текущая позиция
     */
    const glm::vec3& getPosition() const { return position_; }
    
    /**
     * Получить мировую позицию (с учетом родителя)
     * @return glm::vec3 мировая позиция
     */
    glm::vec3 getWorldPosition() const;
    
    /**
     * Изменить позицию относительно текущей (delta)
     * @param delta смещение
     */
    void translate(const glm::vec3& delta);
    
    // ========== Вращение ==========
    
    /**
     * Установить вращение через кватернион
     * @param rotation кватернион (w, x, y, z)
     */
    void setRotation(const glm::quat& rotation);
    
    /**
     * Установить вращение через углы Эйлера (в радианах)
     * @param eulerAngles углы X, Y, Z в радианах
     */
    void setRotationEuler(const glm::vec3& eulerAngles);
    
    /**
     * Получить вращение как кватернион
     * @return const glm::quat& текущее вращение
     */
    const glm::quat& getRotation() const { return rotation_; }
    
    /**
     * Получить вращение как углы Эйлера (в радианах)
     * @return glm::vec3 углы X, Y, Z
     */
    glm::vec3 getRotationEuler() const;
    
    /**
     * Повернуть вокруг оси (в локальных координатах)
     * @param axis ось вращения (должна быть нормализована)
     * @param angleRadians угол в радианах
     */
    void rotate(const glm::vec3& axis, float angleRadians);
    
    // ========== Масштаб ==========
    
    /**
     * Установить масштаб
     * @param scale новый масштаб (1.0 = нормальный размер)
     */
    void setScale(const glm::vec3& scale);
    
    /**
     * Получить масштаб
     * @return const glm::vec3& текущий масштаб
     */
    const glm::vec3& getScale() const { return scale_; }
    
    /**
     * Установить одинаковый масштаб по всем осям
     * @param uniformScale масштаб для XYZ
     */
    void setUniformScale(float uniformScale);
    
    // ========== Векторы направления ==========
    
    /**
     * Получить локальный вектор "вперед" (Z axis в локальных координатах)
     * @return glm::vec3 нормализованный вектор
     */
    glm::vec3 getForward() const;
    
    /**
     * Получить локальный вектор "вверх" (Y axis в локальных координатах)
     * @return glm::vec3 нормализованный вектор
     */
    glm::vec3 getUp() const;
    
    /**
     * Получить локальный вектор "вправо" (X axis в локальных координатах)
     * @return glm::vec3 нормализованный вектор
     */
    glm::vec3 getRight() const;
    
    // ========== Иерархия ==========
    
    /**
     * Установить родительский трансформ
     * @param parent указатель на родителя (может быть nullptr)
     */
    void setParent(Transform* parent);
    
    /**
     * Получить родителя
     * @return Transform* указатель на родителя или nullptr
     */
    Transform* getParent() const { return parent_; }
    
    /**
     * Синхронизировать мировую позицию при изменении родителя
     */
    void updateWorldPosition();

private:
    // Локальные трансформации
    glm::vec3 position_;          ///< Локальная позиция
    glm::quat rotation_;          ///< Локальное вращение (кватернион)
    glm::vec3 scale_;             ///< Локальный масштаб
    
    // Кэш для оптимизации
    mutable glm::mat4 matrix_;    ///< Кэшированная матрица
    mutable bool matrix_dirty_;   ///< Флаг необходимости пересчета матрицы
    
    // Иерархия
    Transform* parent_;           ///< Указатель на родителя
};
