#pragma once

#include <string>
#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <unordered_map>

/**
 * @class Shader
 * @brief Управление GLSL шейдер программой
 * 
 * Компилирует и линкует vertex и fragment шейдеры,
 * управляет uniform переменными.
 */
class Shader {
public:
    /**
     * Конструктор по умолчанию
     * Создает пустую шейдер программу
     */
    Shader();
    
    /**
     * Конструктор с путями к файлам
     * @param vertexPath путь к vertex шейдеру
     * @param fragmentPath путь к fragment шейдеру
     */
    Shader(const std::string& vertexPath, const std::string& fragmentPath);
    
    /**
     * Деструктор
     * Удаляет шейдер программу из GPU
     */
    ~Shader();
    
    // ========== Компиляция и линкование ==========
    
    /**
     * Загрузить и скомпилировать шейдеры из файлов
     * @param vertexPath путь к vertex шейдеру
     * @param fragmentPath путь к fragment шейдеру
     * @return true если успешно скомпилирован
     */
    bool loadFromFile(const std::string& vertexPath, const std::string& fragmentPath);
    
    /**
     * Компилировать шейдеры из исходного кода
     * @param vertexSource исходный код vertex шейдера
     * @param fragmentSource исходный код fragment шейдера
     * @return true если успешно скомпилирован
     */
    bool loadFromSource(const std::string& vertexSource, const std::string& fragmentSource);
    
    /**
     * Проверить статус компиляции
     * @return true если шейдер скомпилирован и готов к использованию
     */
    bool isValid() const { return program_id_ != 0; }
    
    // ========== Использование ==========
    
    /**
     * Активировать эту шейдер программу
     * Все следующие draw call'ы будут использовать эту программу
     */
    void use() const;
    
    /**
     * Получить ID программы
     * @return unsigned int ID программы
     */
    unsigned int getProgramId() const { return program_id_; }
    
    // ========== Uniform переменные ==========
    
    /**
     * Установить uniform целое число
     * @param name имя uniform переменной
     * @param value значение
     */
    void setInt(const std::string& name, int value);
    
    /**
     * Установить uniform float
     * @param name имя uniform переменной
     * @param value значение
     */
    void setFloat(const std::string& name, float value);
    
    /**
     * Установить uniform vec2
     * @param name имя uniform переменной
     * @param value значение
     */
    void setVec2(const std::string& name, const glm::vec2& value);
    
    /**
     * Установить uniform vec3
     * @param name имя uniform переменной
     * @param value значение
     */
    void setVec3(const std::string& name, const glm::vec3& value);
    
    /**
     * Установить uniform vec4
     * @param name имя uniform переменной
     * @param value значение
     */
    void setVec4(const std::string& name, const glm::vec4& value);
    
    /**
     * Установить uniform mat2
     * @param name имя uniform переменной
     * @param matrix матрица
     */
    void setMat2(const std::string& name, const glm::mat2& matrix);
    
    /**
     * Установить uniform mat3
     * @param name имя uniform переменной
     * @param matrix матрица
     */
    void setMat3(const std::string& name, const glm::mat3& matrix);
    
    /**
     * Установить uniform mat4
     * @param name имя uniform переменной
     * @param matrix матрица
     */
    void setMat4(const std::string& name, const glm::mat4& matrix);

private:
    unsigned int program_id_;                ///< ID шейдер программы
    
    /**
     * Получить ID uniform переменной
     * Кэширует результаты для оптимизации
     * @param name имя переменной
     * @return int ID uniform переменной
     */
    int getUniformLocation(const std::string& name);
    
    std::unordered_map<std::string, int> uniform_cache_;   ///< Кэш ID uniform переменных
};
