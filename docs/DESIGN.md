# UI и UX Дизайн

## Обзор интерфейса (Beta v0.1)

```
┌─────────────────────────────────────────────────────────────────────────┐
│ 3D Editor Beta v0.1.0                                [_] [□] [X]       │
├─────────────────────────────────────────────────────────────────────────┤
│ File  Edit  View  Create  Object  Mode                                  │
├──────────────┬──────────────────────────┬─────────────────────────────┤
│              │                          │                             │
│  Outliner    │   3D VIEWPORT            │  Properties Panel           │
│  ─────────   │                          │  ────────────────           │
│              │   (рабочая область)      │                             │
│  ☐ Cube      │                          │  Name: Sphere               │
│  ☑ Sphere    │   ◇─────◇                │  Type: Mesh                 │
│    (select)  │    \   /                 │  ID: 2                      │
│  ☐ Ground    │     ◇                    │                             │
│              │    / \                   │  Transform:                 │
│  [+ Add...]  │   ◇───◇ (mesh)           │    Position:  [0] [0] [0]   │
│              │                          │    Rotation:  [0] [0] [0]   │
│              │                          │    Scale:     [1] [1] [1]   │
│              │  [Gizmo arrows]          │                             │
│              │                          │  Material:                  │
│              │  Grid background         │    Color: [███] (edit)      │
│              │                          │    Roughness: [====]  0.5   │
│              │                          │                             │
│              │                          │  [Delete Object]            │
├──────────────┴──────────────────────────┴─────────────────────────────┤
│  Mode: [Object Mode▼] | Gizmo: [Move▼] | Selection: 1/3 | FPS: 60     │
└─────────────────────────────────────────────────────────────────────────┘
```

## Компоненты интерфейса

### 1. Меню (не реализовано в v0.1)

**File:**
- New Scene
- Open Scene
- Save Scene
- Exit

**Edit:**
- Undo (Ctrl+Z)
- Redo (Ctrl+Y)
- Duplicate (Shift+D)

**View:**
- Reset Camera (Home)
- Focus on Selection (.)
- Toggle Grid
- Toggle Gizmo

**Create:**
- Cube
- Sphere
- Plane
- Cylinder
- Capsule

**Object:**
- Delete (Del)
- Rename (F2)

**Mode:**
- Object Mode (Tab)
- Edit Mode (Tab)

### 2. Outliner (левая панель)

**Функции:**
- Иерархическое отображение объектов сцены
- Выбор объектов (click)
- Multi-select (Shift+click)
- Видимость (глазик icon)
- Drag & drop для переупорядочивания

**Кнопки:**
- [+ Add...] для добавления новых объектов

### 3. 3D Viewport (центр)

**Элементы:**
- Основная рабочая область для редактирования
- Grid (сетка в основании)
- Оси координат (маленькие красная/зелёная/синяя стрелки в углу)
- Светлый background для контрастности

**Управление:**
- Левая кнопка мыши: выбор объектов (ray-casting)
- Средняя кнопка мыши: вращение камеры (orbit)
- Правая кнопка мыши: панорамирование (pan)
- Прокрутка: масштабирование (zoom)

### 4. Properties Panel (правая панель)

**Вкладки (при наличии):**

**Transform:**
- Position (X, Y, Z) - слайдеры + текстовые поля
- Rotation (X, Y, Z) - в градусах или радианах
- Scale (X, Y, Z) - однородный или отдельный

**Material:**
- Color - цветовой picker
- Roughness - слайдер 0.0 - 1.0
- (В будущем: Metallic, Normal maps, и т.д.)

**Geometry:**
- Vertex Count
- Face Count
- Edge Count
- (В будущем: UV mapping, etc)

### 5. Status Bar (внизу)

Показывает:
- Текущий режим (Object Mode / Edit Mode)
- Активный Gizmo (Move / Rotate / Scale)
- Количество выбранных объектов
- FPS счетчик
- Подсказки по управлению

## Соглашения цветов

| Элемент | Цвет | RGB |
|---------|------|-----|
| Background | Темно-серый | #2D2D2D |
| X-ось | Красный | #FF0000 |
| Y-ось | Зеленый | #00FF00 |
| Z-ось | Синий | #0000FF |
| Выбранный объект | Оранжевый outline | #FFA500 |
| Выделение text | Белый | #FFFFFF |
| Panel background | Серый | #3C3C3C |

## Горячие клавиши (v0.1)

| Клавиша | Действие |
|---------|----------|
| ESC | Выход из приложения |
| Q | Toggle wireframe режим |
| Delete | Удалить выбранный объект |
| (планировать на v0.2+) |  |
| Tab | Toggle Object/Edit Mode |
| X | Delete выбранные элементы (в Edit Mode) |
| E | Extrude (в Edit Mode) |
| G | Grab/Move (Alt для оси) |
| R | Rotate (Alt для оси) |
| S | Scale (Alt для оси) |
| Middle Mouse | Orbit camera |
| Right Mouse | Pan camera |
| Scroll | Zoom camera |

## Дизайн принципы

1. **Простота** — минимум компонентов, максимум функциональности
2. **Контрастность** — легко различимые элементы интерфейса
3. **Консистентность** — единый стиль во всем UI
4. **Доступность** — горячие клавиши для всех основных операций
5. **Ясность** — подсказки и описания для каждого инструмента

## Будущие обновления UI (v0.2+)

- Timeline для анимаций
- Shader editor в правой панели
- Asset browser
- Material preview
- Undo/Redo история
- Search функция в outliner'е
- Customizable hotkeys
