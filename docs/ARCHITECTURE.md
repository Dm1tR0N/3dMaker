# Архитектура 3D Editor Beta

## Обзор системы

Приложение построено на модульной архитектуре с четкой разделением ответственности. Каждый модуль отвечает за одну область функциональности.

## Основные компоненты

### 1. Ядро (Core)

**Transform** — система трансформаций объектов
- Хранит: позицию (Vec3), вращение (Quaternion), масштаб (Vec3)
- Методы: getMatrix(), updateFromParent()
- Поддерживает иерархию объектов

**Mesh** — геометрические данные
- Вершины (position, normal, texCoord)
- Индексы для рисования
- Буферы OpenGL (VAO, VBO, EBO)
- Методы: load(), unload(), render()

**SceneObject** — объект сцены
- Содержит: Transform, Mesh, Material, свойства
- Может иметь родителя (иерархия)
- Методы: getWorldMatrix(), serialize()

**SceneGraph** — управление сценой
- Иерархия объектов (tree structure)
- Выбор/деселект объектов
- Итерация по объектам (BFS/DFS)

### 2. Графика (Graphics)

**Shader** — программа шейдеров
- Компилирует vertex и fragment шейдеры
- Управляет uniform переменными
- Методы: use(), setMat4(), setVec3(), setFloat()

**Renderer** — система рендеринга
- Управляет viewport и состоянием OpenGL
- Рисует объекты сцены
- Передает матрицы (model, view, projection)

**Primitives** — генератор примитивов
- Функции: createCube(), createSphere(), createPlane(), createCylinder()
- Генерируют вершины и индексы

**Gizmo** — трансформация объектов визуально
- Рисует стрелки/кольца для манипуляции
- Ray-casting для определения оси
- Следит за drag'ом мыши

### 3. Пользовательский интерфейс (UI)

**UIManager** — координирует все UI элементы
- Инициализирует Dear ImGui
- Управляет панелями

**Panel** (базовый класс)
- PropertiesPanel — свойства выбранного объекта
- OutlinerPanel — список объектов сцены
- CreatePanel — создание новых объектов

### 4. Ввод (Input)

**InputManager** — обработка клавиатуры, мыши
- Хранит состояние кнопок
- Callbacks для событий
- Методы: isKeyPressed(), getMousePosition(), getMouseDelta()

### 5. Утилиты (Utils)

**MathHelper** — вспомогательные функции математики
- Преобразование между Euler и Quaternion
- Ray-casting
- Матричные операции

**FileIO** — сохранение/загрузка сцены
- JSON сериализация
- Методы: saveScene(), loadScene()

## Диаграмма зависимостей

```
main.cpp
  └── Application
       ├── SceneGraph (Core)
       │    ├── SceneObject (Core)
       │    │    ├── Transform (Core)
       │    │    ├── Mesh (Core)
       │    │    └── Material (Core)
       │    └── Renderer (Graphics)
       │         ├── Shader (Graphics)
       │         └── Primitives (Graphics)
       ├── Camera (Core)
       ├── InputManager (Input)
       ├── UIManager (UI)
       │    ├── PropertiesPanel (UI)
       │    ├── OutlinerPanel (UI)
       │    └── CreatePanel (UI)
       └── Gizmo (Graphics)
```

## Паттерны проектирования

### Singleton

- **InputManager** — единственный менеджер ввода
- **UIManager** — единственный менеджер UI

### Component Pattern

- **SceneObject** как контейнер компонентов (Transform, Mesh, Material)

### Observer Pattern

- Система выбора объектов (onObjectSelected callback)

### Factory Pattern

- **Primitives** — фабрика для создания примитивов

## Соглашения кода

### Именование

- **Классы**: PascalCase (Camera, SceneObject, InputManager)
- **Функции/методы**: camelCase (getMatrix, updateTransform)
- **Переменные**: snake_case (view_matrix, object_count)
- **Константы**: UPPER_CASE (MAX_OBJECTS, DEFAULT_FOV)

### Инкапсуляция

- **Public**: интерфейс для других модулей
- **Protected**: методы для наследников
- **Private**: внутренняя реализация
- Используем getter/setter для важных свойств

### Комментирование

- Docstring комментарии для public методов
- Инлайн комментарии для сложной логики
- Избегаем очевидных комментариев

### Пример класса (правильный стиль):

```cpp
/**
 * @class Transform
 * @brief Система трансформации объектов (позиция, вращение, масштаб)
 */
class Transform {
public:
    Transform();
    ~Transform() = default;
    
    /**
     * Получить матрицу трансформации (TRS)
     * @return glm::mat4 матрица трансформации
     */
    glm::mat4 getMatrix() const;
    
    /**
     * Установить позицию в мировых координатах
     * @param position новая позиция
     */
    void setPosition(const glm::vec3& position);
    
    // Getters
    const glm::vec3& getPosition() const { return position_; }
    const glm::quat& getRotation() const { return rotation_; }
    const glm::vec3& getScale() const { return scale_; }

private:
    glm::vec3 position_;
    glm::quat rotation_;
    glm::vec3 scale_;
    
    // Флаг для lazy evaluation матрицы
    mutable glm::mat4 matrix_;
    mutable bool matrix_dirty_;
};
```

## Расширяемость

### Добавление нового примитива

1. Добавить функцию в `Primitives` (e.g., `createTorus()`)
2. Обновить `CreatePanel` с новым пунктом меню
3. Добавить строку в документацию

### Добавление нового режима редактирования

1. Создать класс, наследующийся от `EditMode`
2. Реализовать методы: `onKeyDown()`, `onMouseDrag()`, `render()`
3. Зарегистрировать в `Editor::setEditMode()`

### Добавление новой панели UI

1. Создать класс, наследующийся от `Panel`
2. Реализовать `render()`, где рисуешь ImGui код
3. Добавить в `UIManager::render()`

## Будущие оптимизации

- **Batch rendering** для множества объектов
- **Frustum culling** для невидимых объектов
- **Quadtree/Octree** для быстрого поиска объектов
- **Multi-threading** для сложных операций редактирования
- **Undo/Redo** система
