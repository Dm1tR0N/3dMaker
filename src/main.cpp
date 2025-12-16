#include <GLFW/glfw3.h>
#include <glad/glad.h>
#include <iostream>
#include <memory>

#include "core/transform.h"
#include "core/mesh.h"
#include "core/scene_object.h"
#include "core/scene_graph.h"
#include "core/camera.h"
#include "graphics/shader.h"
#include "graphics/renderer.h"
#include "graphics/primitives.h"
#include "input/input_manager.h"

// Константы окна
const int WINDOW_WIDTH = 1280;
const int WINDOW_HEIGHT = 720;
const char* WINDOW_TITLE = "3D Editor Beta v0.1.0";

// Глобальные переменные (плохая практика, но для простоты)
Camera g_camera;
Renderer g_renderer;
SceneGraph g_scene;
InputManager& g_inputManager = InputManager::getInstance();

// Callback для обработки ввода
void glfwCharCallback(GLFWwindow* window, unsigned int codepoint) {
    // Для будущих текстовых вводов (UI)
}

void glfwKeyCallback(GLFWwindow* window, int key, int scancode, int action, int mods) {
    if (action == GLFW_PRESS) {
        if (key == GLFW_KEY_ESCAPE) {
            glfwSetWindowShouldClose(window, true);
        } else if (key == GLFW_KEY_Q) {
            // Переключение wireframe режима
            g_renderer.setWireframeMode(!g_renderer.isWireframeModeEnabled());
        } else if (key == GLFW_KEY_DELETE) {
            // Удалить выбранный объект
            auto selected = g_scene.getSelectedObject();
            if (selected) {
                g_scene.removeObject(selected->getId());
            }
        }
        
        if (key >= 0 && key < 512) {
            g_inputManager.isKeyPressed(key);  // Пока просто логируем
        }
    }
}

void glfwMouseButtonCallback(GLFWwindow* window, int button, int action, int mods) {
    // Для picking и гизмо управления
}

void glfwCursorPosCallback(GLFWwindow* window, double xpos, double ypos) {
    // Для камеры управления
    static double lastX = xpos, lastY = ypos;
    
    double deltaX = xpos - lastX;
    double deltaY = ypos - lastY;
    
    lastX = xpos;
    lastY = ypos;
    
    // Middle Mouse: Orbit
    if (glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_MIDDLE) == GLFW_PRESS) {
        g_camera.orbit(deltaX, deltaY, 0.01f);
    }
    
    // Right Mouse: Pan
    if (glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_RIGHT) == GLFW_PRESS) {
        g_camera.pan(deltaX, deltaY, 0.01f);
    }
}

void glfwScrollCallback(GLFWwindow* window, double xoffset, double yoffset) {
    g_camera.zoom(yoffset, 0.1f);
}

void glfwWindowSizeCallback(GLFWwindow* window, int width, int height) {
    g_renderer.setViewportSize(width, height);
    g_camera.setAspectRatio(static_cast<float>(width) / static_cast<float>(height));
}

bool initializeGLFW() {
    if (!glfwInit()) {
        std::cerr << "Failed to initialize GLFW" << std::endl;
        return false;
    }
    
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
    glfwWindowHint(GLFW_SAMPLES, 4);  // MSAA x4
    
    return true;
}

GLFWwindow* createWindow() {
    GLFWwindow* window = glfwCreateWindow(WINDOW_WIDTH, WINDOW_HEIGHT, WINDOW_TITLE, nullptr, nullptr);
    
    if (!window) {
        std::cerr << "Failed to create GLFW window" << std::endl;
        glfwTerminate();
        return nullptr;
    }
    
    glfwMakeContextCurrent(window);
    glfwSwapInterval(1);  // V-sync
    
    return window;
}

bool initializeGLAD() {
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        std::cerr << "Failed to initialize GLAD" << std::endl;
        return false;
    }
    
    // Вывод информации об OpenGL
    std::cout << "OpenGL Version: " << glGetString(GL_VERSION) << std::endl;
    std::cout << "GLSL Version: " << glGetString(GL_SHADING_LANGUAGE_VERSION) << std::endl;
    
    return true;
}

void createDefaultScene() {
    // Создаем куб
    auto cubeMesh = Primitives::createCube(1.0f);
    auto cube = std::make_shared<SceneObject>("Cube", cubeMesh);
    cube->setColor(glm::vec3(1.0f, 0.0f, 0.0f));
    cube->getTransform().setPosition(glm::vec3(-2.0f, 0.0f, 0.0f));
    g_scene.addObject(cube);
    
    // Создаем сферу
    auto sphereMesh = Primitives::createSphere(1.0f, 2);
    auto sphere = std::make_shared<SceneObject>("Sphere", sphereMesh);
    sphere->setColor(glm::vec3(0.0f, 1.0f, 0.0f));
    sphere->getTransform().setPosition(glm::vec3(2.0f, 0.0f, 0.0f));
    g_scene.addObject(sphere);
    
    // Создаем плоскость (ground)
    auto planeMesh = Primitives::createPlane(10.0f, 10.0f, 1, 1);
    auto plane = std::make_shared<SceneObject>("Ground", planeMesh);
    plane->setColor(glm::vec3(0.5f, 0.5f, 0.5f));
    plane->getTransform().setPosition(glm::vec3(0.0f, -1.5f, 0.0f));
    g_scene.addObject(plane);
    
    // Выбираем первый объект
    g_scene.selectObject(cube);
    
    std::cout << "Default scene created with " << g_scene.getObjectCount() << " objects" << std::endl;
}

int main() {
    std::cout << "3D Editor Beta v0.1.0" << std::endl;
    std::cout << "====================" << std::endl;
    
    // Инициализируем GLFW
    if (!initializeGLFW()) {
        return -1;
    }
    
    // Создаем окно
    GLFWwindow* window = createWindow();
    if (!window) {
        return -1;
    }
    
    // Инициализируем GLAD
    if (!initializeGLAD()) {
        glfwTerminate();
        return -1;
    }
    
    // Инициализируем рендерер
    if (!g_renderer.initialize(WINDOW_WIDTH, WINDOW_HEIGHT)) {
        std::cerr << "Failed to initialize renderer" << std::endl;
        glfwTerminate();
        return -1;
    }
    
    // Устанавливаем callbacks
    glfwSetKeyCallback(window, glfwKeyCallback);
    glfwSetMouseButtonCallback(window, glfwMouseButtonCallback);
    glfwSetCursorPosCallback(window, glfwCursorPosCallback);
    glfwSetScrollCallback(window, glfwScrollCallback);
    glfwSetWindowSizeCallback(window, glfwWindowSizeCallback);
    glfwSetCharCallback(window, glfwCharCallback);
    
    // Инициализируем камеру
    g_camera.setAspectRatio(static_cast<float>(WINDOW_WIDTH) / static_cast<float>(WINDOW_HEIGHT));
    g_camera.setTarget(glm::vec3(0.0f, 0.0f, 0.0f));
    g_camera.setDistance(5.0f);
    
    // Создаем сцену по умолчанию
    createDefaultScene();
    
    // Main loop
    std::cout << "\nStarting main loop..." << std::endl;
    std::cout << "Controls:" << std::endl;
    std::cout << "  Middle Mouse + Drag: Orbit camera" << std::endl;
    std::cout << "  Right Mouse + Drag: Pan camera" << std::endl;
    std::cout << "  Scroll: Zoom" << std::endl;
    std::cout << "  Q: Toggle wireframe" << std::endl;
    std::cout << "  Delete: Remove selected object" << std::endl;
    std::cout << "  ESC: Exit" << std::endl;
    
    double lastFrameTime = glfwGetTime();
    int frameCount = 0;
    
    while (!glfwWindowShouldClose(window)) {
        // Вычисляем delta time
        double currentTime = glfwGetTime();
        double deltaTime = currentTime - lastFrameTime;
        lastFrameTime = currentTime;
        
        // Update
        g_inputManager.update();
        
        // Render
        g_renderer.beginFrame();
        g_renderer.renderScene(g_scene, g_camera);
        g_renderer.endFrame();
        
        // Swap buffers and poll events
        glfwSwapBuffers(window);
        glfwPollEvents();
        
        // FPS counter
        frameCount++;
        if (frameCount % 60 == 0) {
            double fps = 1.0 / deltaTime;
            std::cout << "FPS: " << static_cast<int>(fps) << std::endl;
        }
    }
    
    std::cout << "Shutting down..." << std::endl;
    
    // Cleanup
    g_renderer.cleanup();
    glfwTerminate();
    
    return 0;
}
