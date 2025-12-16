#include "../graphics/renderer.h"
#include "../core/scene_object.h"
#include <glad/glad.h>
#include <iostream>

Renderer::Renderer()
    : viewport_width_(1280), 
      viewport_height_(720),
      clear_color_(0.2f, 0.2f, 0.2f),
      wireframe_mode_(false) {
}

Renderer::~Renderer() {
    cleanup();
}

bool Renderer::initialize(int windowWidth, int windowHeight) {
    viewport_width_ = windowWidth;
    viewport_height_ = windowHeight;
    
    // Инициализируем OpenGL параметры
    glClearColor(clear_color_.r, clear_color_.g, clear_color_.b, 1.0f);
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_CULL_FACE);
    glCullFace(GL_BACK);
    glEnable(GL_MULTISAMPLE);
    
    // Инициализируем шейдеры
    if (!initializeShaders()) {
        std::cerr << "Failed to initialize shaders" << std::endl;
        return false;
    }
    
    glViewport(0, 0, viewport_width_, viewport_height_);
    
    return true;
}

void Renderer::cleanup() {
    // Ресурсы шейдера автоматически освобождаются через его деструктор
}

void Renderer::beginFrame() {
    glClearColor(clear_color_.r, clear_color_.g, clear_color_.b, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}

void Renderer::endFrame() {
    // В реальном приложении здесь вызывается glfwSwapBuffers() из main loop
}

void Renderer::renderScene(SceneGraph& sceneGraph, const Camera& camera) {
    default_shader_.use();
    
    glm::mat4 viewMatrix = camera.getViewMatrix();
    glm::mat4 projMatrix = camera.getProjectionMatrix();
    
    for (const auto& object : sceneGraph.getObjects()) {
        if (object->isVisible()) {
            renderObject(object, viewMatrix, projMatrix);
        }
    }
}

void Renderer::renderObject(const std::shared_ptr<SceneObject>& object,
                           const glm::mat4& viewMatrix,
                           const glm::mat4& projectionMatrix) {
    if (!object->hasMesh()) return;
    
    default_shader_.use();
    
    // Передаем матрицы
    glm::mat4 modelMatrix = object->getTransform().getWorldMatrix();
    default_shader_.setMat4("model", modelMatrix);
    default_shader_.setMat4("view", viewMatrix);
    default_shader_.setMat4("projection", projectionMatrix);
    
    // Передаем цвет и материальные свойства
    default_shader_.setVec3("objectColor", object->getColor());
    default_shader_.setFloat("roughness", object->getRoughness());
    
    // Освещение (заглушка на пока)
    default_shader_.setVec3("lightPos", glm::vec3(5.0f, 5.0f, 5.0f));
    default_shader_.setVec3("viewPos", glm::vec3(0.0f, 0.0f, 0.0f));  // Заменить на camera position
    
    // Если объект выбран, делаем его ярче
    if (object->isSelected()) {
        default_shader_.setVec3("objectColor", object->getColor() * 1.3f);
    }
    
    // Рендерим меш
    object->getMesh()->render();
}

void Renderer::setClearColor(const glm::vec3& color) {
    clear_color_ = color;
    glClearColor(color.r, color.g, color.b, 1.0f);
}

void Renderer::setViewportSize(int width, int height) {
    viewport_width_ = width;
    viewport_height_ = height;
    glViewport(0, 0, width, height);
}

void Renderer::setWireframeMode(bool enabled) {
    wireframe_mode_ = enabled;
    glPolygonMode(GL_FRONT_AND_BACK, enabled ? GL_LINE : GL_FILL);
}

bool Renderer::initializeShaders() {
    // Простой vertex shader
    const char* vertexShaderSource = R"(
        #version 330 core
        layout (location = 0) in vec3 position;
        layout (location = 1) in vec3 normal;
        layout (location = 2) in vec2 texCoord;
        
        uniform mat4 model;
        uniform mat4 view;
        uniform mat4 projection;
        
        out vec3 fragPos;
        out vec3 fragNormal;
        out vec2 fragTexCoord;
        
        void main() {
            fragPos = vec3(model * vec4(position, 1.0));
            fragNormal = mat3(transpose(inverse(model))) * normal;
            fragTexCoord = texCoord;
            
            gl_Position = projection * view * vec4(fragPos, 1.0);
        }
    )";
    
    // Простой fragment shader
    const char* fragmentShaderSource = R"(
        #version 330 core
        in vec3 fragPos;
        in vec3 fragNormal;
        in vec2 fragTexCoord;
        
        uniform vec3 objectColor;
        uniform float roughness;
        uniform vec3 lightPos;
        uniform vec3 viewPos;
        
        out vec4 FragColor;
        
        void main() {
            vec3 norm = normalize(fragNormal);
            vec3 lightDir = normalize(lightPos - fragPos);
            
            float diff = max(dot(norm, lightDir), 0.0);
            vec3 diffuse = diff * objectColor;
            
            vec3 ambient = 0.3 * objectColor;
            
            FragColor = vec4(ambient + diffuse, 1.0);
        }
    )";
    
    return default_shader_.loadFromSource(vertexShaderSource, fragmentShaderSource);
}
