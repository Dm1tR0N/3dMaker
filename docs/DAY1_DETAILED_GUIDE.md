# Подробное руководство для разработчика - День 1: Foundation

## Что было реализовано в v0.1.0

### Базовая структура

Проект организован как чистое C++17 приложение с OpenGL 3.3+ графикой. Структура папок отражает модульную архитектуру:

```
3dMaker/
├── src/
│   ├── core/        — Ядро приложения (Transform, Mesh, Scene Graph)
│   ├── graphics/    — Графический движок (Shader, Renderer, Primitives)
│   ├── input/       — Обработка ввода
│   ├── utils/       — Математические функции
│   └── main.cpp     — Точка входа
├── shaders/         — GLSL шейдеры
├── docs/            — Полная документация
└── CMakeLists.txt   — Конфигурация сборки
```

### Основные классы

#### 1. **Transform** (`src/core/transform.h/cpp`)

Система трансформации объектов с поддержкой иерархии.

**Ключевые особенности:**
- Локальные и мировые координаты
- Кватернион для вращения (избегаем gimbal lock)
- Матричное кэширование для оптимизации
- Поддержка parent-child отношений

**Пример:**
```cpp
Transform t;
t.setPosition(glm::vec3(5, 0, 0));
t.setRotationEuler(glm::vec3(45°, 0, 0));  // X-rotation 45 градусов
glm::mat4 model = t.getWorldMatrix();
```

**Важные детали:**
- Используется матрица в порядке: TRS (Translation * Rotation * Scale)
- При изменении параметра устанавливается флаг `matrix_dirty_`
- Матрица пересчитывается лениво (lazy evaluation)

#### 2. **Mesh** (`src/core/mesh.h/cpp`)

Хранит геометрию и управляет OpenGL буферами.

**Структура вершины:**
```cpp
struct Vertex {
    glm::vec3 position;   // Локальные координаты (-0.5 до 0.5 для куба)
    glm::vec3 normal;     // Направление нормали для освещения
    glm::vec2 texCoord;   // Координаты текстуры (0 до 1)
};
```

**OpenGL Setup:**
- VAO (Vertex Array Object) — содержит описание формата вершин
- VBO (Vertex Buffer Object) — буфер с данными вершин
- EBO (Element Buffer Object) — индексы для glDrawElements

**Пример создания куба:**
```cpp
// 8 вершин куба на координатах ±0.5
// 24 итоговых вершины (по 4 на каждую грань для правильных нормалей)
// 36 индексов (6 граней × 2 треугольника × 3 индекса)
auto cubeMesh = Primitives::createCube(1.0f);
```

#### 3. **SceneObject** (`src/core/scene_object.h/cpp`)

Представляет объект в сцене с уникальным ID.

```cpp
auto cube = std::make_shared<SceneObject>("Cube", cubeMesh);
cube->setColor(glm::vec3(1, 0, 0));  // Красный цвет
cube->getTransform().setPosition(glm::vec3(2, 0, 0));
```

**ID система:**
- Каждый объект получает уникальный ID при создании
- Статический счетчик `s_nextId` инкрементируется
- Используется для быстрого поиска в SceneGraph

#### 4. **SceneGraph** (`src/core/scene_graph.h/cpp`)

Управляет всеми объектами сцены и их выбором.

```cpp
SceneGraph scene;
scene.addObject(cube);
scene.selectObject(cube);  // Один объект выбран

auto selected = scene.getSelectedObject();  // Вернет cube
```

**Система выбора:**
- `multiSelect=false` — замена выделения (как в Blender с Shift)
- `multiSelect=true` — добавление к выделению
- Коллбэки для событий выбора и удаления

#### 5. **Camera** (`src/core/camera.h/cpp`)

Орбитальная камера, как в Blender.

```cpp
Camera camera;
camera.setTarget(glm::vec3(0, 0, 0));
camera.setDistance(5.0f);

// Управление мышью
camera.orbit(deltaX, deltaY, 0.01f);     // Middle Mouse
camera.pan(deltaX, deltaY, 0.01f);       // Right Mouse
camera.zoom(scrollDelta, 0.1f);          // Scroll
```

**Математика:**
```
position.x = target.x + distance * cos(pitch) * sin(yaw)
position.y = target.y + distance * sin(pitch)
position.z = target.z + distance * cos(pitch) * cos(yaw)
```

**Ограничения:**
- Pitch: -89° до +89° (избегаем flip'а на экваторе)
- Distance: 0.1 до 500.0

### Система графики

#### 1. **Shader** (`src/graphics/shader.h/cpp`)

```cpp
Shader shader("shaders/default.vert", "shaders/default.frag");

shader.use();
shader.setMat4("model", modelMatrix);
shader.setVec3("objectColor", glm::vec3(1, 0, 0));
```

**Особенности:**
- Кэширование uniform locations (чтобы не вызывать glGetUniformLocation каждый раз)
- Автоматическая компиляция с проверкой ошибок
- Методы для всех типов uniform (int, float, vec*, mat*)

#### 2. **Renderer** (`src/graphics/renderer.h/cpp`)

```cpp
Renderer renderer;
renderer.initialize(1280, 720);

// В main loop
renderer.beginFrame();
renderer.renderScene(scene, camera);
renderer.endFrame();
```

**Встроенные шейдеры:**
- Вершинный шейдер с TRS трансформациями и нормалями
- Фрагментный шейдер с Phong-подобным освещением (ambient + diffuse)

#### 3. **Primitives** (`src/graphics/primitives.h/cpp`)

Фабрика для создания стандартных форм.

**Куб:**
```
        2-------3
       /|      /|
      6-+-----7 |
      | 0-----+-1
      |/      |/
      4-------5
```
- 8 вершин икосаэдра
- 24 вершины итого (4 на грань для нормалей)
- 36 индексов (12 треугольников)

**Сфера:**
- Икосфера (geodesic sphere)
- 20 начальных треугольников икосаэдра
- Subdivisions для большей детализации
- Автоматическое вычисление нормалей

**Плоскость:**
- Сегментируется для большей гибкости
- По умолчанию 1×1, можно изменять ширину/высоту
- Нормаль всегда (0, 1, 0)

**Цилиндр:**
- Параметризуется по радиусу верхнего/нижнего и высоте
- 32 сегмента вокруг оси по умолчанию
- Поддерживает конусы (разные радиусы)

### Ввод

#### InputManager (Singleton)

```cpp
auto& input = InputManager::getInstance();

if (input.isKeyPressed(GLFW_KEY_W)) {
    // Клавиша W удерживается
}

if (input.isMouseButtonJustPressed(GLFW_MOUSE_BUTTON_LEFT)) {
    // Левая кнопка мыши только что нажата (в этом frame'е)
}
```

**Три состояния для каждой кнопки:**
1. `pressed` — удерживается в данный момент
2. `justPressed` — нажата в этом frame'е (устанавливается один раз)
3. `justReleased` — отпущена в этом frame'е

**Обновление:**
```cpp
// Каждый frame перед обработкой ввода
input.update();  // Обнуляет justPressed/justReleased флаги
```

### Математические утилиты

#### MathHelper namespace

**Преобразования:**
```cpp
// Euler (радианы) → Quaternion
glm::quat q = MathHelper::eulerToQuaternion({0.785f, 0, 0});  // 45°

// Quaternion → Euler (радианы)
glm::vec3 euler = MathHelper::quaternionToEuler(q);
```

**Ray Casting (для picking):**
```cpp
MathHelper::Ray ray{cameraPos, rayDirection};

float distance;
if (MathHelper::rayIntersectsAABB(ray, boxMin, boxMax, distance)) {
    // Луч пересекает bounding box на расстоянии distance
}
```

## Main Loop в деталях

```cpp
while (!glfwWindowShouldClose(window)) {
    // === INPUT ===
    g_inputManager.update();  // Обнуляет just-флаги
    
    // Обработка камеры (в callbacks)
    if (glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_MIDDLE) == GLFW_PRESS) {
        g_camera.orbit(deltaX, deltaY);
    }
    
    // === RENDER ===
    g_renderer.beginFrame();        // Clear буферов
    g_renderer.renderScene(g_scene, g_camera);  // Рендер всех объектов
    g_renderer.endFrame();          // (Ничего не делает, но место для future logic)
    
    // === DISPLAY ===
    glfwSwapBuffers(window);        // Показать кадр
    glfwPollEvents();               // Обработать события GLFW
}
```

## Управление памятью

**shared_ptr для объектов:**
```cpp
// Автоматическое управление памятью
std::shared_ptr<SceneObject> cube = std::make_shared<SceneObject>("Cube");
scene.addObject(cube);  // scene владеет копией shared_ptr
// Память освободится когда последний shared_ptr будет удален
```

**Буферы OpenGL:**
- Явно создаются в `Mesh::initialize()`
- Явно удаляются в `Mesh::cleanup()`
- Деструктор `~Mesh()` вызывает cleanup()

## Соглашения кода в проекте

### Переменные-члены класса
```cpp
class MyClass {
private:
    int count_;                // Суффикс подчеркивание
    glm::vec3 position_;       // для переменных-членов
    mutable bool dirty_;       // mutable для кэшей
};
```

### Константность
```cpp
// Все что читает, помечается const
const glm::vec3& getPosition() const { return position_; }

// Параметры передаются по const reference если большие
void setMesh(const std::shared_ptr<Mesh>& mesh);

// Но shared_ptr может быть по значению для передачи владения
void addObject(std::shared_ptr<SceneObject> object);
```

### Документация
```cpp
/**
 * @brief Короткое описание
 * 
 * Длинное описание если нужно.
 * 
 * @param param1 описание параметра
 * @param param2 описание параметра
 * @return тип возвращаемого значения и описание
 */
void myFunction(int param1, const std::string& param2);
```

## Следующие шаги (День 2)

День 2 будет сфокусирован на:
1. Интеграции Dear ImGui для UI
2. Реализации Outliner и Properties панелей
3. Реализации system для выбора объектов (ray-casting)
4. Улучшении управления камерой с гизмо (Move, Rotate, Scale)

## Структура коммитов

Все изменения дробятся на логические коммиты:
- v0.1.0 Foundation: Основная структура и классы
- docs: Документация и шейдеры

Каждый коммит содержит:
- Конкретную функциональность
- Обновленную документацию
- Правильное сообщение коммита
