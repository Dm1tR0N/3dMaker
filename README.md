# 3D Editor Beta

Профессиональный настольный 3D-редактор, вдохновленный Blender, но более простой и понятный. Разработан на C++ с использованием OpenGL.

## 📋 Версионирование

- **v0.1.0** — Foundation (окно, OpenGL, примитивы, камера)
- **v0.2.0** — Edit Mode + Extrude
- **v0.3.0** — Материалы и освещение
- **v0.4.0** — Импорт моделей
- **v0.5.0** — Экспорт форматов

## 📚 Документация

Вся документация находится в папке `/docs`. Структура:

- `docs/ARCHITECTURE.md` — Архитектура приложения и дизайн компонентов
- `docs/BUILD.md` — Инструкции по сборке проекта
- `docs/DESIGN.md` — Дизайн UI и UX-концепции
- `docs/API.md` — API документация основных классов

## 🚀 Быстрый старт

```bash
# Клонирование и инициализация
git clone https://github.com/Dm1tR0N/3dMaker.git
cd 3dMaker

# Сборка (Windows)
mkdir build
cd build
cmake .. -G "Visual Studio 16 2019"
cmake --build . --config Release

# Запуск
3dMaker.exe
```

Подробнее см. в `docs/BUILD.md`

## 🏗️ Структура проекта

```
3dMaker/
├── src/
│   ├── core/          # Ядро приложения (Scene Graph, Transform, Mesh)
│   ├── graphics/      # Система рендеринга (Shader, Renderer, Primitives)
│   ├── ui/            # Пользовательский интерфейс (ImGui)
│   ├── input/         # Обработка ввода
│   ├── utils/         # Утилиты (JSON, Math helpers)
│   └── main.cpp       # Точка входа
├── shaders/           # GLSL шейдеры
├── assets/            # Ресурсы (сцены, текстуры)
├── docs/              # Документация
└── libs/              # Внешние библиотеки
    ├── glad/          # OpenGL loader
    ├── imgui/         # UI library
    └── glm/           # Math library (header-only)
```

## 🛠️ Используемые технологии

- **Язык**: C++17
- **Графика**: OpenGL 3.3+
- **Оконная система**: GLFW
- **UI**: Dear ImGui
- **Математика**: GLM
- **Сборка**: CMake

## 🤝 Разработка

Каждая фаза разработки сопровождается:
- Clean OOP архитектурой
- Подробными комментариями в коде
- Обновлением документации
- Коммитами в Git

## 📖 Чтение кода

Рекомендуемый порядок изучения:

1. `src/core/transform.h` — Базовая система трансформаций
2. `src/core/mesh.h` — Структура меша
3. `src/graphics/shader.h` — Система шейдеров
4. `src/graphics/renderer.h` — Рендерер
5. `src/core/scene_graph.h` — Scene Graph

## 📝 Лицензия

MIT License
