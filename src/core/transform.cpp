#include "transform.h"
#include <glm/gtx/euler_angles.hpp>
#include <cmath>

Transform::Transform()
    : position_(0.0f), 
      rotation_(1.0f, 0.0f, 0.0f, 0.0f),  // Identity quaternion
      scale_(1.0f), 
      matrix_dirty_(true),
      parent_(nullptr) {
}

glm::mat4 Transform::getLocalMatrix() const {
    if (matrix_dirty_) {
        glm::mat4 translation = glm::translate(glm::mat4(1.0f), position_);
        glm::mat4 rotation = glm::mat4_cast(rotation_);
        glm::mat4 scale = glm::scale(glm::mat4(1.0f), scale_);
        
        matrix_ = translation * rotation * scale;
        matrix_dirty_ = false;
    }
    return matrix_;
}

glm::mat4 Transform::getWorldMatrix() const {
    if (parent_ != nullptr) {
        return parent_->getWorldMatrix() * getLocalMatrix();
    }
    return getLocalMatrix();
}

void Transform::setPosition(const glm::vec3& position) {
    position_ = position;
    matrix_dirty_ = true;
}

glm::vec3 Transform::getWorldPosition() const {
    glm::vec4 worldPos = getWorldMatrix() * glm::vec4(0.0f, 0.0f, 0.0f, 1.0f);
    return glm::vec3(worldPos);
}

void Transform::translate(const glm::vec3& delta) {
    position_ += delta;
    matrix_dirty_ = true;
}

void Transform::setRotation(const glm::quat& rotation) {
    rotation_ = rotation;
    matrix_dirty_ = true;
}

void Transform::setRotationEuler(const glm::vec3& eulerAngles) {
    // Преобразуем Euler углы в кватернион
    glm::vec3 radians = eulerAngles;
    
    // Z-Y-X порядок (как в Blender)
    float cy = std::cos(radians.z * 0.5f);
    float sy = std::sin(radians.z * 0.5f);
    float cp = std::cos(radians.y * 0.5f);
    float sp = std::sin(radians.y * 0.5f);
    float cr = std::cos(radians.x * 0.5f);
    float sr = std::sin(radians.x * 0.5f);
    
    rotation_ = glm::quat(
        cr * cp * cy + sr * sp * sy,
        sr * cp * cy - cr * sp * sy,
        cr * sp * cy + sr * cp * sy,
        cr * cp * sy - sr * sp * cy
    );
    
    matrix_dirty_ = true;
}

glm::vec3 Transform::getRotationEuler() const {
    return glm::eulerAngles(rotation_);
}

void Transform::rotate(const glm::vec3& axis, float angleRadians) {
    glm::quat rotation = glm::angleAxis(angleRadians, axis);
    rotation_ = rotation * rotation_;
    matrix_dirty_ = true;
}

void Transform::setScale(const glm::vec3& scale) {
    scale_ = scale;
    matrix_dirty_ = true;
}

void Transform::setUniformScale(float uniformScale) {
    scale_ = glm::vec3(uniformScale);
    matrix_dirty_ = true;
}

glm::vec3 Transform::getForward() const {
    return glm::normalize(glm::vec3(getLocalMatrix() * glm::vec4(0.0f, 0.0f, -1.0f, 0.0f)));
}

glm::vec3 Transform::getUp() const {
    return glm::normalize(glm::vec3(getLocalMatrix() * glm::vec4(0.0f, 1.0f, 0.0f, 0.0f)));
}

glm::vec3 Transform::getRight() const {
    return glm::normalize(glm::vec3(getLocalMatrix() * glm::vec4(1.0f, 0.0f, 0.0f, 0.0f)));
}

void Transform::setParent(Transform* parent) {
    parent_ = parent;
    matrix_dirty_ = true;
}

void Transform::updateWorldPosition() {
    matrix_dirty_ = true;
}
