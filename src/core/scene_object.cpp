#include "scene_object.h"

int SceneObject::s_nextId = 1;

SceneObject::SceneObject(const std::string& name, std::shared_ptr<Mesh> mesh)
    : id_(s_nextId++),
      name_(name),
      visible_(true),
      selected_(false),
      mesh_(mesh),
      color_(1.0f, 1.0f, 1.0f),
      roughness_(0.5f) {
}
