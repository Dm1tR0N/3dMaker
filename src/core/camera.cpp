#include "camera.h"
#include <glm/gtc/matrix_transform.hpp>
#include <cmath>

Camera::Camera()
    : target_(0.0f, 0.0f, 0.0f),
      distance_(5.0f),
      pitch_(0.0f),
      yaw_(45.0f),
      fov_degrees_(45.0f),
      aspect_ratio_(16.0f / 9.0f),
      near_plane_(0.1f),
      far_plane_(1000.0f) {
    updatePosition();
}

glm::mat4 Camera::getViewMatrix() const {
    glm::vec3 pos = getPosition();
    return glm::lookAt(pos, target_, glm::vec3(0.0f, 1.0f, 0.0f));
}

glm::mat4 Camera::getProjectionMatrix() const {
    return glm::perspective(glm::radians(fov_degrees_), aspect_ratio_, near_plane_, far_plane_);
}

void Camera::setFieldOfView(float fovDegrees) {
    fov_degrees_ = glm::clamp(fovDegrees, 10.0f, 120.0f);
}

void Camera::setClipPlanes(float nearPlane, float farPlane) {
    near_plane_ = glm::max(nearPlane, 0.01f);
    far_plane_ = glm::max(farPlane, near_plane_ + 0.1f);
}

glm::vec3 Camera::getPosition() const {
    float radPitch = glm::radians(pitch_);
    float radYaw = glm::radians(yaw_);
    
    float x = target_.x + distance_ * cos(radPitch) * sin(radYaw);
    float y = target_.y + distance_ * sin(radPitch);
    float z = target_.z + distance_ * cos(radPitch) * cos(radYaw);
    
    return glm::vec3(x, y, z);
}

void Camera::setDistance(float distance) {
    distance_ = glm::clamp(distance, MIN_DISTANCE, MAX_DISTANCE);
}

void Camera::orbit(float deltaMouseX, float deltaMouseY, float sensitivity) {
    yaw_ += deltaMouseX * sensitivity * 10.0f;
    pitch_ -= deltaMouseY * sensitivity * 10.0f;
    
    // Зажимаем pitch чтобы избежать flip'а
    pitch_ = glm::clamp(pitch_, MIN_PITCH, MAX_PITCH);
    
    // Нормализуем yaw
    if (yaw_ > 360.0f) yaw_ -= 360.0f;
    if (yaw_ < 0.0f) yaw_ += 360.0f;
    
    updatePosition();
}

void Camera::pan(float deltaMouseX, float deltaMouseY, float sensitivity) {
    glm::vec3 right = getRight();
    glm::vec3 up(0.0f, 1.0f, 0.0f);
    
    target_ -= right * (deltaMouseX * sensitivity * distance_ * 0.1f);
    target_ += up * (deltaMouseY * sensitivity * distance_ * 0.1f);
    
    updatePosition();
}

void Camera::zoom(float scrollDelta, float zoomFactor) {
    distance_ *= (1.0f - scrollDelta * zoomFactor);
    distance_ = glm::clamp(distance_, MIN_DISTANCE, MAX_DISTANCE);
    
    updatePosition();
}

glm::vec3 Camera::getForward() const {
    return glm::normalize(target_ - getPosition());
}

glm::vec3 Camera::getRight() const {
    return glm::normalize(glm::cross(getForward(), getUp()));
}

void Camera::focusOn(const glm::vec3& center, float radius) {
    target_ = center;
    distance_ = radius * 2.5f;
    distance_ = glm::clamp(distance_, MIN_DISTANCE, MAX_DISTANCE);
    
    updatePosition();
}

void Camera::updatePosition() {
    // Позиция обновляется через getPosition(), которая пересчитывается каждый раз
}
