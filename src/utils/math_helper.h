#pragma once

#include <glm/glm.hpp>
#include <glm/gtc/quaternion.hpp>

/**
 * @namespace MathHelper
 * @brief Вспомогательные математические функции
 */
namespace MathHelper {

// ========== Преобразование Euler <-> Quaternion ==========

/**
 * Преобразовать углы Эйлера в кватернион
 * @param eulerAngles углы в радианах (X, Y, Z)
 * @return glm::quat кватернион
 */
glm::quat eulerToQuaternion(const glm::vec3& eulerAngles);

/**
 * Преобразовать кватернион в углы Эйлера
 * @param quat кватернион
 * @return glm::vec3 углы в радианах (X, Y, Z)
 */
glm::vec3 quaternionToEuler(const glm::quat& quat);

// ========== Ray Casting ==========

/**
 * @struct Ray
 * @brief Луч в 3D пространстве
 */
struct Ray {
    glm::vec3 origin;      ///< Начало луча
    glm::vec3 direction;   ///< Направление (должно быть нормализовано)
};

/**
 * Проверить пересечение луча с AABB (axis-aligned bounding box)
 * @param ray луч
 * @param boxMin минимальная точка боксa
 * @param boxMax максимальная точка бокса
 * @param outDistance расстояние до пересечения (если успешно)
 * @return true если луч пересекает бокс
 */
bool rayIntersectsAABB(const Ray& ray, const glm::vec3& boxMin, 
                       const glm::vec3& boxMax, float& outDistance);

/**
 * Проверить пересечение луча со сферой
 * @param ray луч
 * @param sphereCenter центр сферы
 * @param sphereRadius радиус сферы
 * @param outDistance расстояние до пересечения (если успешно)
 * @return true если луч пересекает сферу
 */
bool rayIntersectsSphere(const Ray& ray, const glm::vec3& sphereCenter,
                        float sphereRadius, float& outDistance);

/**
 * Проверить пересечение луча с плоскостью
 * @param ray луч
 * @param planeNormal нормаль плоскости (должна быть нормализована)
 * @param planePoint точка на плоскости
 * @param outDistance расстояние до пересечения (если успешно)
 * @return true если луч пересекает плоскость
 */
bool rayIntersectsPlane(const Ray& ray, const glm::vec3& planeNormal,
                       const glm::vec3& planePoint, float& outDistance);

/**
 * Получить точку на луче на расстоянии distance от origin'а
 * @param ray луч
 * @param distance расстояние
 * @return glm::vec3 точка на луче
 */
glm::vec3 getRayPoint(const Ray& ray, float distance);

// ========== Матричные операции ==========

/**
 * Получить позицию из матрицы трансформации
 * @param matrix матрица
 * @return glm::vec3 позиция
 */
glm::vec3 extractPosition(const glm::mat4& matrix);

/**
 * Получить масштаб из матрицы трансформации
 * @param matrix матрица
 * @return glm::vec3 масштаб
 */
glm::vec3 extractScale(const glm::mat4& matrix);

/**
 * Нормализовать матрицу вращения (убрать масштаб)
 * @param matrix матрица
 * @return glm::mat4 нормализованная матрица
 */
glm::mat4 normalizeRotationMatrix(const glm::mat4& matrix);

// ========== Утилиты ==========

/**
 * Ограничить значение между min и max
 * @param value значение
 * @param min минимум
 * @param max максимум
 * @return ограниченное значение
 */
template<typename T>
T clamp(T value, T min, T max) {
    return value < min ? min : (value > max ? max : value);
}

/**
 * Линейная интерполяция между двумя значениями
 * @param a начальное значение
 * @param b конечное значение
 * @param t параметр интерполяции (0 - a, 1 - b)
 * @return интерполированное значение
 */
template<typename T>
T lerp(T a, T b, float t) {
    return a + (b - a) * t;
}

/**
 * Сферическая линейная интерполяция для кватернионов
 * @param q1 первый кватернион
 * @param q2 второй кватернион
 * @param t параметр интерполяции (0 - q1, 1 - q2)
 * @return интерполированный кватернион
 */
glm::quat slerp(const glm::quat& q1, const glm::quat& q2, float t);

}  // namespace MathHelper
