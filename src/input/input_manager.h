#pragma once

#include <glm/glm.hpp>
#include <glm/gtc/quaternion.hpp>
#include <vector>

/**
 * @class InputManager
 * @brief Управление вводом (клавиатура, мышь)
 * 
 * Singleton класс для обработки всех событий ввода.
 * Предоставляет текущее состояние кнопок и движения мыши.
 */
class InputManager {
public:
    /**
     * Получить единственный экземпляр (Singleton)
     * @return InputManager& ссылка на экземпляр
     */
    static InputManager& getInstance();
    
    // Удаляем копирование
    InputManager(const InputManager&) = delete;
    InputManager& operator=(const InputManager&) = delete;
    
    // ========== Клавиатура ==========
    
    /**
     * Проверить, нажата ли клавиша
     * @param key код клавиши (использовать GLFW_KEY_*)
     * @return true если клавиша нажата
     */
    bool isKeyPressed(int key) const;
    
    /**
     * Проверить, была ли клавиша нажата в этом frame'е
     * (отличается от isKeyPressed() которая проверяет текущее состояние)
     * @param key код клавиши
     * @return true если клавиша была нажата
     */
    bool isKeyJustPressed(int key) const;
    
    /**
     * Проверить, была ли клавиша отпущена в этом frame'е
     * @param key код клавиши
     * @return true если клавиша была отпущена
     */
    bool isKeyJustReleased(int key) const;
    
    // ========== Мышь - кнопки ==========
    
    /**
     * Проверить, нажата ли кнопка мыши
     * @param button код кнопки (использовать GLFW_MOUSE_BUTTON_*)
     * @return true если кнопка нажата
     */
    bool isMouseButtonPressed(int button) const;
    
    /**
     * Проверить, была ли кнопка мыши нажата в этом frame'е
     * @param button код кнопки
     * @return true если кнопка была нажата
     */
    bool isMouseButtonJustPressed(int button) const;
    
    /**
     * Проверить, была ли кнопка мыши отпущена в этом frame'е
     * @param button код кнопки
     * @return true если кнопка была отпущена
     */
    bool isMouseButtonJustReleased(int button) const;
    
    // ========== Мышь - позиция ==========
    
    /**
     * Получить позицию мыши в экранных координатах
     * @return glm::vec2 позиция (x, y)
     */
    glm::vec2 getMousePosition() const { return mouse_position_; }
    
    /**
     * Получить позицию мыши в экранных координатах (инт версия)
     * @return glm::ivec2 позиция (x, y)
     */
    glm::ivec2 getMousePositionInt() const;
    
    /**
     * Получить изменение позиции мыши за последний frame
     * @return glm::vec2 дельта (dx, dy)
     */
    glm::vec2 getMouseDelta() const { return mouse_delta_; }
    
    // ========== Мышь - прокрутка ==========
    
    /**
     * Получить значение прокрутки мышью
     * Положительное = прокрутка вверх, отрицательное = вниз
     * @return float значение прокрутки
     */
    float getScrollDelta() const { return scroll_delta_; }
    
    // ========== Обновление состояния ==========
    
    /**
     * Обновить состояние ввода
     * Вызывается каждый frame перед обработкой событий
     */
    void update();
    
    /**
     * Обнулить состояние
     * Вызывается при инициализации
     */
    void reset();

private:
    /**
     * Приватный конструктор (Singleton)
     */
    InputManager();
    
    /**
     * Деструктор
     */
    ~InputManager() = default;
    
    // Состояние клавиатуры
    static constexpr int NUM_KEYS = 512;
    bool key_pressed_[NUM_KEYS];
    bool key_just_pressed_[NUM_KEYS];
    bool key_just_released_[NUM_KEYS];
    
    // Состояние мыши
    static constexpr int NUM_MOUSE_BUTTONS = 8;
    bool mouse_button_pressed_[NUM_MOUSE_BUTTONS];
    bool mouse_button_just_pressed_[NUM_MOUSE_BUTTONS];
    bool mouse_button_just_released_[NUM_MOUSE_BUTTONS];
    
    glm::vec2 mouse_position_;
    glm::vec2 mouse_last_position_;
    glm::vec2 mouse_delta_;
    float scroll_delta_;
    
    friend class Application;  // Для доступа к приватным методам из Application
};
