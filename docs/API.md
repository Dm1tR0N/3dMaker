# API Документация

## Основные классы и методы

### Transform

Система трансформации объектов (позиция, вращение, масштаб).

```cpp
class Transform {
    // Матричные операции
    glm::mat4 getLocalMatrix() const;
    glm::mat4 getWorldMatrix() const;
    
    // Позиция
    void setPosition(const glm::vec3& position);
    const glm::vec3& getPosition() const;
    glm::vec3 getWorldPosition() const;
    void translate(const glm::vec3& delta);
    
    // Вращение
    void setRotation(const glm::quat& rotation);
    void setRotationEuler(const glm::vec3& eulerAngles);
    const glm::quat& getRotation() const;
    glm::vec3 getRotationEuler() const;
    void rotate(const glm::vec3& axis, float angleRadians);
    
    // Масштаб
    void setScale(const glm::vec3& scale);
    const glm::vec3& getScale() const;
    void setUniformScale(float uniformScale);
    
    // Направления
    glm::vec3 getForward() const;
    glm::vec3 getUp() const;
    glm::vec3 getRight() const;
    
    // Иерархия
    void setParent(Transform* parent);
    Transform* getParent() const;
};
```

**Пример использования:**
```cpp
Transform transform;
transform.setPosition(glm::vec3(0, 1, 0));
transform.setRotationEuler(glm::vec3(glm::radians(45.0f), 0, 0));
transform.setUniformScale(2.0f);

glm::mat4 modelMatrix = transform.getWorldMatrix();
shader.setMat4("model", modelMatrix);
```

---

### Mesh

Геометрические данные и OpenGL буферы.

```cpp
class Mesh {
    // Инициализация
    void initialize();
    void cleanup();
    bool isInitialized() const;
    
    // Доступ к данным
    const std::vector<Vertex>& getVertices() const;
    const std::vector<unsigned int>& getIndices() const;
    size_t getVertexCount() const;
    size_t getIndexCount() const;
    
    // Рендеринг
    void render() const;
    
    // Геометрические операции
    void computeNormals();
    void getBoundingBox(glm::vec3& outMin, glm::vec3& outMax) const;
};
```

**Структура вершины:**
```cpp
struct Vertex {
    glm::vec3 position;   // Локальные координаты
    glm::vec3 normal;     // Нормаль для освещения
    glm::vec2 texCoord;   // Координаты текстуры
};
```

**Пример создания меша вручную:**
```cpp
std::vector<Vertex> vertices = {
    {{0, 0, 0}, {0, 1, 0}, {0, 0}},
    {{1, 0, 0}, {0, 1, 0}, {1, 0}},
    {{0, 1, 0}, {0, 1, 0}, {0, 1}},
};

std::vector<unsigned int> indices = {0, 1, 2};

auto mesh = std::make_shared<Mesh>(vertices, indices);
mesh->initialize();
```

---

### SceneObject

Объект сцены (содержит Transform, Mesh и материальные свойства).

```cpp
class SceneObject {
    // Основные свойства
    int getId() const;
    void setName(const std::string& name);
    const std::string& getName() const;
    void setVisible(bool visible);
    bool isVisible() const;
    
    // Трансформация
    Transform& getTransform();
    const Transform& getTransform() const;
    
    // Геометрия
    void setMesh(std::shared_ptr<Mesh> mesh);
    std::shared_ptr<Mesh> getMesh() const;
    bool hasMesh() const;
    
    // Материальные свойства
    void setColor(const glm::vec3& color);
    const glm::vec3& getColor() const;
    void setRoughness(float roughness);
    float getRoughness() const;
    
    // Выделение
    void setSelected(bool selected);
    bool isSelected() const;
};
```

**Пример:**
```cpp
auto cube = std::make_shared<SceneObject>("MyCube", cubeMesh);
cube->setColor(glm::vec3(1.0f, 0.0f, 0.0f));
cube->getTransform().setPosition(glm::vec3(0, 0, 0));
cube->setSelected(true);
```

---

### SceneGraph

Управление всеми объектами сцены.

```cpp
class SceneGraph {
    // Управление объектами
    void addObject(std::shared_ptr<SceneObject> object);
    bool removeObject(int id);
    std::shared_ptr<SceneObject> getObjectById(int id) const;
    std::shared_ptr<SceneObject> getObjectByName(const std::string& name) const;
    const std::vector<std::shared_ptr<SceneObject>>& getObjects() const;
    size_t getObjectCount() const;
    void clear();
    
    // Выбор объектов
    void selectObject(std::shared_ptr<SceneObject> object, bool multiSelect = false);
    void selectObjectById(int id, bool multiSelect = false);
    void deselectAll();
    std::shared_ptr<SceneObject> getSelectedObject() const;
    const std::vector<std::shared_ptr<SceneObject>>& getSelectedObjects() const;
    size_t getSelectedCount() const;
    bool isObjectSelected(const std::shared_ptr<SceneObject>& object) const;
    
    // Коллбэки
    void setOnObjectSelected(ObjectSelectedCallback callback);
    void setOnObjectRemoved(ObjectRemovedCallback callback);
};
```

**Пример:**
```cpp
SceneGraph scene;

auto cube = std::make_shared<SceneObject>("Cube", cubeMesh);
scene.addObject(cube);

// Выбрать объект
scene.selectObject(cube);

// Удалить объект
scene.removeObject(cube->getId());

// Коллбэк при выборе
scene.setOnObjectSelected([](auto obj) {
    std::cout << "Selected: " << obj->getName() << std::endl;
});
```

---

### Camera

Орбитальная камера (как в Blender).

```cpp
class Camera {
    // Матрицы
    glm::mat4 getViewMatrix() const;
    glm::mat4 getProjectionMatrix() const;
    
    // Параметры
    void setFieldOfView(float fovDegrees);
    float getFieldOfView() const;
    void setAspectRatio(float aspect);
    void setClipPlanes(float nearPlane, float farPlane);
    
    // Позиционирование
    glm::vec3 getPosition() const;
    glm::vec3 getTarget() const;
    void setTarget(const glm::vec3& target);
    float getDistance() const;
    void setDistance(float distance);
    
    // Управление
    void orbit(float deltaMouseX, float deltaMouseY, float sensitivity = 0.01f);
    void pan(float deltaMouseX, float deltaMouseY, float sensitivity = 0.01f);
    void zoom(float scrollDelta, float zoomFactor = 0.1f);
    
    // Утилиты
    glm::vec3 getForward() const;
    glm::vec3 getUp() const;
    glm::vec3 getRight() const;
    void focusOn(const glm::vec3& center, float radius = 1.0f);
};
```

**Пример:**
```cpp
Camera camera;
camera.setAspectRatio(1280.0f / 720.0f);
camera.setTarget(glm::vec3(0, 0, 0));
camera.setDistance(5.0f);

// В loop'е
if (middleMousePressed) {
    camera.orbit(mouseDeltaX, mouseDeltaY);
}

glm::mat4 view = camera.getViewMatrix();
glm::mat4 proj = camera.getProjectionMatrix();
```

---

### Shader

Управление GLSL шейдер программой.

```cpp
class Shader {
    // Загрузка
    bool loadFromFile(const std::string& vertexPath, const std::string& fragmentPath);
    bool loadFromSource(const std::string& vertexSource, const std::string& fragmentSource);
    bool isValid() const;
    
    // Использование
    void use() const;
    unsigned int getProgramId() const;
    
    // Uniform переменные
    void setInt(const std::string& name, int value);
    void setFloat(const std::string& name, float value);
    void setVec2(const std::string& name, const glm::vec2& value);
    void setVec3(const std::string& name, const glm::vec3& value);
    void setVec4(const std::string& name, const glm::vec4& value);
    void setMat2(const std::string& name, const glm::mat2& matrix);
    void setMat3(const std::string& name, const glm::mat3& matrix);
    void setMat4(const std::string& name, const glm::mat4& matrix);
};
```

**Пример:**
```cpp
Shader shader("shaders/default.vert", "shaders/default.frag");
if (shader.isValid()) {
    shader.use();
    shader.setMat4("model", modelMatrix);
    shader.setMat4("view", viewMatrix);
    shader.setMat4("projection", projMatrix);
    shader.setVec3("objectColor", glm::vec3(1, 0, 0));
}
```

---

### Renderer

Система рендеринга.

```cpp
class Renderer {
    // Инициализация
    bool initialize(int windowWidth, int windowHeight);
    void cleanup();
    
    // Рендеринг
    void beginFrame();
    void endFrame();
    void renderScene(SceneGraph& sceneGraph, const Camera& camera);
    void renderObject(const std::shared_ptr<SceneObject>& object,
                     const glm::mat4& viewMatrix,
                     const glm::mat4& projectionMatrix);
    
    // Параметры
    void setClearColor(const glm::vec3& color);
    void setViewportSize(int width, int height);
    void setWireframeMode(bool enabled);
    bool isWireframeModeEnabled() const;
    
    // Getters
    const Shader& getDefaultShader() const;
    int getViewportWidth() const;
    int getViewportHeight() const;
};
```

**Пример:**
```cpp
Renderer renderer;
renderer.initialize(1280, 720);

// В main loop
renderer.beginFrame();
renderer.renderScene(scene, camera);
renderer.endFrame();
```

---

### Primitives

Генератор примитивов.

```cpp
namespace Primitives {
    std::shared_ptr<Mesh> createCube(float size = 1.0f);
    std::shared_ptr<Mesh> createSphere(float radius = 1.0f, int subdivisions = 2);
    std::shared_ptr<Mesh> createPlane(float width = 1.0f, float height = 1.0f,
                                       int widthSegments = 1, int heightSegments = 1);
    std::shared_ptr<Mesh> createCylinder(float radiusTop = 1.0f, float radiusBottom = 1.0f,
                                          float height = 2.0f, int radialSegments = 32,
                                          int heightSegments = 1);
    std::shared_ptr<Mesh> createCapsule(float radius = 1.0f, float height = 2.0f);
}
```

**Пример:**
```cpp
auto cubeMesh = Primitives::createCube(2.0f);
auto sphereMesh = Primitives::createSphere(1.5f, 3);
auto planeMesh = Primitives::createPlane(10.0f, 10.0f);

auto cube = std::make_shared<SceneObject>("Cube", cubeMesh);
scene.addObject(cube);
```

---

## MathHelper

Вспомогательные математические функции.

```cpp
namespace MathHelper {
    // Преобразования
    glm::quat eulerToQuaternion(const glm::vec3& eulerAngles);
    glm::vec3 quaternionToEuler(const glm::quat& quat);
    
    // Ray casting
    struct Ray { glm::vec3 origin; glm::vec3 direction; };
    bool rayIntersectsAABB(const Ray& ray, const glm::vec3& boxMin, 
                          const glm::vec3& boxMax, float& outDistance);
    bool rayIntersectsSphere(const Ray& ray, const glm::vec3& sphereCenter,
                            float sphereRadius, float& outDistance);
    bool rayIntersectsPlane(const Ray& ray, const glm::vec3& planeNormal,
                           const glm::vec3& planePoint, float& outDistance);
    glm::vec3 getRayPoint(const Ray& ray, float distance);
    
    // Матрицы
    glm::vec3 extractPosition(const glm::mat4& matrix);
    glm::vec3 extractScale(const glm::mat4& matrix);
    glm::mat4 normalizeRotationMatrix(const glm::mat4& matrix);
    
    // Интерполяция
    template<typename T> T clamp(T value, T min, T max);
    template<typename T> T lerp(T a, T b, float t);
    glm::quat slerp(const glm::quat& q1, const glm::quat& q2, float t);
}
```

---

## InputManager (Singleton)

```cpp
class InputManager {
    static InputManager& getInstance();
    
    // Клавиатура
    bool isKeyPressed(int key) const;
    bool isKeyJustPressed(int key) const;
    bool isKeyJustReleased(int key) const;
    
    // Мышь
    bool isMouseButtonPressed(int button) const;
    bool isMouseButtonJustPressed(int button) const;
    bool isMouseButtonJustReleased(int button) const;
    glm::vec2 getMousePosition() const;
    glm::ivec2 getMousePositionInt() const;
    glm::vec2 getMouseDelta() const;
    float getScrollDelta() const;
    
    // Обновление
    void update();
    void reset();
};
```

**Пример:**
```cpp
auto& input = InputManager::getInstance();

if (input.isKeyPressed(GLFW_KEY_W)) {
    // W нажата
}

if (input.isMouseButtonJustPressed(GLFW_MOUSE_BUTTON_LEFT)) {
    // Левая кнопка мыши только что нажата
}
```

---

## Пространство имен и организация

Все классы находятся в глобальном пространстве имен (для простоты).

**Функции находятся в namespace'ах:**
- `Primitives::` — генератор примитивов
- `MathHelper::` — математические функции

## Будущие улучшения API

- Материалы (Material класс)
- Свет (Light класс)
- Камеры (несколько типов камер)
- Edit Mode операции
- Undo/Redo система
- Сериализация сцены
