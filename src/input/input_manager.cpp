#include "../input/input_manager.h"
#include <GLFW/glfw3.h>

InputManager::InputManager() : scroll_delta_(0.0f) {
    reset();
}

InputManager& InputManager::getInstance() {
    static InputManager instance;
    return instance;
}

bool InputManager::isKeyPressed(int key) const {
    if (key >= 0 && key < NUM_KEYS) {
        return key_pressed_[key];
    }
    return false;
}

bool InputManager::isKeyJustPressed(int key) const {
    if (key >= 0 && key < NUM_KEYS) {
        return key_just_pressed_[key];
    }
    return false;
}

bool InputManager::isKeyJustReleased(int key) const {
    if (key >= 0 && key < NUM_KEYS) {
        return key_just_released_[key];
    }
    return false;
}

bool InputManager::isMouseButtonPressed(int button) const {
    if (button >= 0 && button < NUM_MOUSE_BUTTONS) {
        return mouse_button_pressed_[button];
    }
    return false;
}

bool InputManager::isMouseButtonJustPressed(int button) const {
    if (button >= 0 && button < NUM_MOUSE_BUTTONS) {
        return mouse_button_just_pressed_[button];
    }
    return false;
}

bool InputManager::isMouseButtonJustReleased(int button) const {
    if (button >= 0 && button < NUM_MOUSE_BUTTONS) {
        return mouse_button_just_released_[button];
    }
    return false;
}

glm::ivec2 InputManager::getMousePositionInt() const {
    return glm::ivec2(static_cast<int>(mouse_position_.x), static_cast<int>(mouse_position_.y));
}

void InputManager::update() {
    // Обнуляем just pressed/released флаги
    for (int i = 0; i < NUM_KEYS; ++i) {
        key_just_pressed_[i] = false;
        key_just_released_[i] = false;
    }
    
    for (int i = 0; i < NUM_MOUSE_BUTTONS; ++i) {
        mouse_button_just_pressed_[i] = false;
        mouse_button_just_released_[i] = false;
    }
    
    // Обнуляем дельту мыши
    mouse_last_position_ = mouse_position_;
    mouse_delta_ = glm::vec2(0.0f);
    scroll_delta_ = 0.0f;
}

void InputManager::reset() {
    for (int i = 0; i < NUM_KEYS; ++i) {
        key_pressed_[i] = false;
        key_just_pressed_[i] = false;
        key_just_released_[i] = false;
    }
    
    for (int i = 0; i < NUM_MOUSE_BUTTONS; ++i) {
        mouse_button_pressed_[i] = false;
        mouse_button_just_pressed_[i] = false;
        mouse_button_just_released_[i] = false;
    }
    
    mouse_position_ = glm::vec2(0.0f);
    mouse_last_position_ = glm::vec2(0.0f);
    mouse_delta_ = glm::vec2(0.0f);
    scroll_delta_ = 0.0f;
}
