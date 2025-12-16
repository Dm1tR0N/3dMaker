#include "../utils/math_helper.h"
#include <glm/gtx/quaternion.hpp>
#include <cmath>

namespace MathHelper {

glm::quat eulerToQuaternion(const glm::vec3& eulerAngles) {
    glm::vec3 radians = eulerAngles;
    
    float cy = std::cos(radians.z * 0.5f);
    float sy = std::sin(radians.z * 0.5f);
    float cp = std::cos(radians.y * 0.5f);
    float sp = std::sin(radians.y * 0.5f);
    float cr = std::cos(radians.x * 0.5f);
    float sr = std::sin(radians.x * 0.5f);
    
    return glm::quat(
        cr * cp * cy + sr * sp * sy,
        sr * cp * cy - cr * sp * sy,
        cr * sp * cy + sr * cp * sy,
        cr * cp * sy - sr * sp * cy
    );
}

glm::vec3 quaternionToEuler(const glm::quat& q) {
    glm::vec3 angles;
    
    // Roll (X)
    double sinr_cosp = 2 * (q.w * q.x + q.y * q.z);
    double cosr_cosp = 1 - 2 * (q.x * q.x + q.y * q.y);
    angles.x = std::atan2(sinr_cosp, cosr_cosp);
    
    // Pitch (Y)
    double sinp = 2 * (q.w * q.y - q.z * q.x);
    if (std::abs(sinp) >= 1) {
        angles.y = std::copysign(3.14159265f / 2, sinp);
    } else {
        angles.y = std::asin(sinp);
    }
    
    // Yaw (Z)
    double siny_cosp = 2 * (q.w * q.z + q.x * q.y);
    double cosy_cosp = 1 - 2 * (q.y * q.y + q.z * q.z);
    angles.z = std::atan2(siny_cosp, cosy_cosp);
    
    return angles;
}

bool rayIntersectsAABB(const Ray& ray, const glm::vec3& boxMin, const glm::vec3& boxMax, float& outDistance) {
    float tmin = (boxMin.x - ray.origin.x) / (ray.direction.x + 0.0001f);
    float tmax = (boxMax.x - ray.origin.x) / (ray.direction.x + 0.0001f);
    
    if (tmin > tmax) std::swap(tmin, tmax);
    
    float tymin = (boxMin.y - ray.origin.y) / (ray.direction.y + 0.0001f);
    float tymax = (boxMax.y - ray.origin.y) / (ray.direction.y + 0.0001f);
    
    if (tymin > tymax) std::swap(tymin, tymax);
    
    if ((tmin > tymax) || (tymin > tmax)) return false;
    
    if (tymin > tmin) tmin = tymin;
    if (tymax < tmax) tmax = tymax;
    
    float tzmin = (boxMin.z - ray.origin.z) / (ray.direction.z + 0.0001f);
    float tzmax = (boxMax.z - ray.origin.z) / (ray.direction.z + 0.0001f);
    
    if (tzmin > tzmax) std::swap(tzmin, tzmax);
    
    if ((tmin > tzmax) || (tzmin > tmax)) return false;
    
    if (tzmin > tmin) tmin = tzmin;
    if (tzmax < tmax) tmax = tzmax;
    
    outDistance = (tmin >= 0) ? tmin : tmax;
    return outDistance >= 0;
}

bool rayIntersectsSphere(const Ray& ray, const glm::vec3& sphereCenter, float sphereRadius, float& outDistance) {
    glm::vec3 oc = ray.origin - sphereCenter;
    float a = glm::dot(ray.direction, ray.direction);
    float b = 2.0f * glm::dot(oc, ray.direction);
    float c = glm::dot(oc, oc) - sphereRadius * sphereRadius;
    float discriminant = b * b - 4 * a * c;
    
    if (discriminant < 0) return false;
    
    float t = (-b - std::sqrt(discriminant)) / (2 * a);
    if (t < 0) t = (-b + std::sqrt(discriminant)) / (2 * a);
    
    if (t < 0) return false;
    
    outDistance = t;
    return true;
}

bool rayIntersectsPlane(const Ray& ray, const glm::vec3& planeNormal, const glm::vec3& planePoint, float& outDistance) {
    float denom = glm::dot(planeNormal, ray.direction);
    
    if (std::abs(denom) < 0.0001f) return false;
    
    outDistance = glm::dot(planePoint - ray.origin, planeNormal) / denom;
    return outDistance >= 0;
}

glm::vec3 getRayPoint(const Ray& ray, float distance) {
    return ray.origin + ray.direction * distance;
}

glm::vec3 extractPosition(const glm::mat4& matrix) {
    return glm::vec3(matrix[3]);
}

glm::vec3 extractScale(const glm::mat4& matrix) {
    return glm::vec3(
        glm::length(glm::vec3(matrix[0])),
        glm::length(glm::vec3(matrix[1])),
        glm::length(glm::vec3(matrix[2]))
    );
}

glm::mat4 normalizeRotationMatrix(const glm::mat4& matrix) {
    glm::vec3 scale = extractScale(matrix);
    glm::mat4 result = matrix;
    
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) {
            result[i][j] /= scale[i];
        }
    }
    
    return result;
}

glm::quat slerp(const glm::quat& q1, const glm::quat& q2, float t) {
    return glm::slerp(q1, q2, t);
}

}  // namespace MathHelper
