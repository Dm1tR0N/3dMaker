#pragma once

#include "../core/mesh.h"
#include <memory>

/**
 * @namespace Primitives
 * @brief Функции для создания геометрических примитивов
 * 
 * Содержит фабрики для быстрого создания стандартных форм.
 */
namespace Primitives {

/**
 * Создать куб
 * @param size размер куба (по умолчанию 1.0)
 * @return std::shared_ptr<Mesh> меш куба
 */
std::shared_ptr<Mesh> createCube(float size = 1.0f);

/**
 * Создать сферу (икосфера с subdivision)
 * @param radius радиус сферы (по умолчанию 1.0)
 * @param subdivisions количество уровней subdivision (0-4, по умолчанию 2)
 * @return std::shared_ptr<Mesh> меш сферы
 */
std::shared_ptr<Mesh> createSphere(float radius = 1.0f, int subdivisions = 2);

/**
 * Создать плоскость
 * @param width ширина плоскости
 * @param height высота плоскости
 * @param widthSegments количество сегментов по ширине
 * @param heightSegments количество сегментов по высоте
 * @return std::shared_ptr<Mesh> меш плоскости
 */
std::shared_ptr<Mesh> createPlane(float width = 1.0f, float height = 1.0f,
                                   int widthSegments = 1, int heightSegments = 1);

/**
 * Создать цилиндр
 * @param radiusTop радиус верхнего основания
 * @param radiusBottom радиус нижнего основания
 * @param height высота цилиндра
 * @param radialSegments количество сегментов вокруг оси
 * @param heightSegments количество сегментов по высоте
 * @return std::shared_ptr<Mesh> меш цилиндра
 */
std::shared_ptr<Mesh> createCylinder(float radiusTop = 1.0f, float radiusBottom = 1.0f,
                                      float height = 2.0f, int radialSegments = 32,
                                      int heightSegments = 1);

/**
 * Создать капсулу (цилиндр с полусферами на концах)
 * @param radius радиус капсулы
 * @param height высота цилиндрической части
 * @return std::shared_ptr<Mesh> меш капсулы
 */
std::shared_ptr<Mesh> createCapsule(float radius = 1.0f, float height = 2.0f);

}  // namespace Primitives
