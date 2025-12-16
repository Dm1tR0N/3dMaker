#include "scene_graph.h"

SceneGraph::SceneGraph() {
}

void SceneGraph::addObject(std::shared_ptr<SceneObject> object) {
    if (!object) return;
    objects_.push_back(object);
}

bool SceneGraph::removeObject(int id) {
    auto it = std::find_if(objects_.begin(), objects_.end(),
                          [id](const std::shared_ptr<SceneObject>& obj) {
                              return obj->getId() == id;
                          });
    
    if (it != objects_.end()) {
        objects_.erase(it);
        
        // Удаляем из выделенных
        auto sel_it = std::find_if(selected_.begin(), selected_.end(),
                                   [id](const std::shared_ptr<SceneObject>& obj) {
                                       return obj->getId() == id;
                                   });
        if (sel_it != selected_.end()) {
            selected_.erase(sel_it);
        }
        
        if (on_object_removed_) {
            on_object_removed_(id);
        }
        
        return true;
    }
    
    return false;
}

std::shared_ptr<SceneObject> SceneGraph::getObjectById(int id) const {
    auto it = std::find_if(objects_.begin(), objects_.end(),
                          [id](const std::shared_ptr<SceneObject>& obj) {
                              return obj->getId() == id;
                          });
    
    if (it != objects_.end()) {
        return *it;
    }
    
    return nullptr;
}

std::shared_ptr<SceneObject> SceneGraph::getObjectByName(const std::string& name) const {
    auto it = std::find_if(objects_.begin(), objects_.end(),
                          [&name](const std::shared_ptr<SceneObject>& obj) {
                              return obj->getName() == name;
                          });
    
    if (it != objects_.end()) {
        return *it;
    }
    
    return nullptr;
}

void SceneGraph::clear() {
    selected_.clear();
    objects_.clear();
}

void SceneGraph::selectObject(std::shared_ptr<SceneObject> object, bool multiSelect) {
    if (!multiSelect) {
        // Снимаем выделение со всех объектов
        for (auto& obj : selected_) {
            obj->setSelected(false);
        }
        selected_.clear();
    }
    
    if (object) {
        // Проверяем, уже ли выбран
        auto it = std::find(selected_.begin(), selected_.end(), object);
        if (it == selected_.end()) {
            selected_.push_back(object);
            object->setSelected(true);
            
            if (on_object_selected_) {
                on_object_selected_(object);
            }
        }
    }
}

void SceneGraph::selectObjectById(int id, bool multiSelect) {
    auto object = getObjectById(id);
    if (object) {
        selectObject(object, multiSelect);
    }
}

void SceneGraph::deselectAll() {
    for (auto& obj : selected_) {
        obj->setSelected(false);
    }
    selected_.clear();
}

std::shared_ptr<SceneObject> SceneGraph::getSelectedObject() const {
    if (selected_.size() == 1) {
        return selected_[0];
    }
    return nullptr;
}

bool SceneGraph::isObjectSelected(const std::shared_ptr<SceneObject>& object) const {
    auto it = std::find(selected_.begin(), selected_.end(), object);
    return it != selected_.end();
}
