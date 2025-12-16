#pragma once

#include "scene_object.h"
#include <vector>
#include <memory>
#include <functional>

/**
 * @class SceneGraph
 * @brief Управление всеми объектами сцены
 * 
 * Scene Graph хранит иерархию объектов, управляет выбором
 * и предоставляет методы для итерации по объектам.
 */
class SceneGraph {
public:
    /**
     * Конструктор
     */
    SceneGraph();
    
    /**
     * Деструктор
     */
    ~SceneGraph() = default;
    
    // ========== Управление объектами ==========
    
    /**
     * Добавить объект в сцену
     * @param object новый объект
     */
    void addObject(std::shared_ptr<SceneObject> object);
    
    /**
     * Удалить объект из сцены
     * @param id ID удаляемого объекта
     * @return true если успешно удален
     */
    bool removeObject(int id);
    
    /**
     * Получить объект по ID
     * @param id ID объекта
     * @return std::shared_ptr<SceneObject> или nullptr если не найден
     */
    std::shared_ptr<SceneObject> getObjectById(int id) const;
    
    /**
     * Получить объект по имени
     * @param name имя объекта
     * @return std::shared_ptr<SceneObject> или nullptr если не найден
     */
    std::shared_ptr<SceneObject> getObjectByName(const std::string& name) const;
    
    /**
     * Получить все объекты
     * @return const std::vector<std::shared_ptr<SceneObject>>&
     */
    const std::vector<std::shared_ptr<SceneObject>>& getObjects() const { return objects_; }
    
    /**
     * Получить количество объектов
     * @return size_t количество объектов в сцене
     */
    size_t getObjectCount() const { return objects_.size(); }
    
    /**
     * Очистить сцену (удалить все объекты)
     */
    void clear();
    
    // ========== Выбор объектов ==========
    
    /**
     * Выбрать объект
     * @param object выбираемый объект (или nullptr для деселекта)
     * @param multiSelect если true, добавляет в выделение; если false, заменяет
     */
    void selectObject(std::shared_ptr<SceneObject> object, bool multiSelect = false);
    
    /**
     * Выбрать объект по ID
     * @param id ID объекта
     * @param multiSelect если true, добавляет в выделение
     */
    void selectObjectById(int id, bool multiSelect = false);
    
    /**
     * Снять все выделение
     */
    void deselectAll();
    
    /**
     * Получить выбранный объект (только если выбран один)
     * @return std::shared_ptr<SceneObject> выбранный объект или nullptr
     */
    std::shared_ptr<SceneObject> getSelectedObject() const;
    
    /**
     * Получить все выбранные объекты
     * @return const std::vector<std::shared_ptr<SceneObject>>&
     */
    const std::vector<std::shared_ptr<SceneObject>>& getSelectedObjects() const { return selected_; }
    
    /**
     * Получить количество выбранных объектов
     * @return size_t количество
     */
    size_t getSelectedCount() const { return selected_.size(); }
    
    /**
     * Проверить, выбран ли объект
     * @param object проверяемый объект
     * @return true если выбран
     */
    bool isObjectSelected(const std::shared_ptr<SceneObject>& object) const;
    
    // ========== Коллбэки ==========
    
    /**
     * Функция callback когда объект выбран
     * Сигнатура: void(std::shared_ptr<SceneObject>)
     */
    using ObjectSelectedCallback = std::function<void(std::shared_ptr<SceneObject>)>;
    
    /**
     * Установить callback для события выбора
     * @param callback функция обратного вызова
     */
    void setOnObjectSelected(ObjectSelectedCallback callback) { on_object_selected_ = callback; }
    
    /**
     * Функция callback когда объект удален
     * Сигнатура: void(int id)
     */
    using ObjectRemovedCallback = std::function<void(int)>;
    
    /**
     * Установить callback для события удаления
     * @param callback функция обратного вызова
     */
    void setOnObjectRemoved(ObjectRemovedCallback callback) { on_object_removed_ = callback; }

private:
    std::vector<std::shared_ptr<SceneObject>> objects_;        ///< Все объекты сцены
    std::vector<std::shared_ptr<SceneObject>> selected_;       ///< Выбранные объекты
    
    // Коллбэки
    ObjectSelectedCallback on_object_selected_;
    ObjectRemovedCallback on_object_removed_;
};
