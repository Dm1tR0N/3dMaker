# Инструкции по сборке

## Требования

### Windows

- Visual Studio 2019+ или Visual Studio Build Tools
- CMake 3.15+
- Git

### macOS

- Xcode Command Line Tools
- CMake 3.15+
- Git

### Linux

- GCC 7+ или Clang 5+
- CMake 3.15+
- Git
- Пакеты: `libglfw3-dev`, `libgl1-mesa-dev`

## Подготовка окружения

### Windows (рекомендуется)

```powershell
# Установка через Chocolatey (если не установлены)
choco install cmake git

# Клонирование репозитория
git clone https://github.com/Dm1tR0N/3dMaker.git
cd 3dMaker

# Создание папки сборки
mkdir build
cd build

# Генерация проекта Visual Studio
cmake .. -G "Visual Studio 16 2019"
# или для более новых версий:
# cmake .. -G "Visual Studio 17 2022"

# Сборка (Release рекомендуется)
cmake --build . --config Release

# Запуск
Release\3dMaker.exe
```

### macOS

```bash
# Установка зависимостей через Homebrew
brew install cmake glfw3

git clone https://github.com/Dm1tR0N/3dMaker.git
cd 3dMaker

mkdir build && cd build
cmake .. -DCMAKE_BUILD_TYPE=Release
make -j4

./3dMaker
```

### Linux (Ubuntu/Debian)

```bash
# Установка зависимостей
sudo apt-get update
sudo apt-get install -y build-essential cmake git libglfw3-dev libgl1-mesa-dev

git clone https://github.com/Dm1tR0N/3dMaker.git
cd 3dMaker

mkdir build && cd build
cmake .. -DCMAKE_BUILD_TYPE=Release
make -j4

./3dMaker
```

## Переменные CMake

При генерации проекта можно использовать следующие опции:

```bash
# Включить debug информацию
cmake .. -DCMAKE_BUILD_TYPE=Debug

# Специфицировать путь к компилятору
cmake .. -DCMAKE_CXX_COMPILER=/usr/bin/clang++

# Отключить какой-то компонент (если реализовано)
cmake .. -DBUILD_TESTS=OFF
```

## Структура сборки

```
build/
├── 3dMaker.exe (или 3dMaker на Linux/macOS)
├── CMakeFiles/
├── CMakeCache.txt
└── ...
```

## Решение проблем

### Ошибка: "CMake not found"

**Решение:**
```bash
# Windows: Добавить CMake в PATH
# или переустановить CMake, выбрав "Add CMake to the system PATH"

# Linux:
sudo apt-get install cmake

# macOS:
brew install cmake
```

### Ошибка: "Visual Studio compiler not found"

**Решение:**
```powershell
# Переинсталлировать Visual Studio Build Tools
# Скачать с: https://visualstudio.microsoft.com/visual-cpp-build-tools/

# Или выбрать другой генератор:
cmake .. -G "MinGW Makefiles"  # если установлен MinGW
```

### Ошибка: "glfw3 not found"

**Linux:**
```bash
sudo apt-get install libglfw3-dev
```

**macOS:**
```bash
brew install glfw3
```

**Windows:**
GLFW будет загружена автоматически через FetchContent в CMakeLists.txt

## Отладка

### Debug сборка

```bash
cd build
cmake .. -DCMAKE_BUILD_TYPE=Debug
cmake --build . --config Debug
```

Debug бинарь содержит символы для отладчика.

### Запуск через отладчик (Visual Studio)

```powershell
# Сборка проекта в Visual Studio
cmake --build . --config Debug

# Открыть в Visual Studio
start 3dMaker.sln

# Нажать F5 для запуска с отладкой
```

## Чистка сборки

```bash
cd build
cmake --build . --target clean

# или полная очистка:
cd ..
rm -rf build
mkdir build && cd build
cmake .. -DCMAKE_BUILD_TYPE=Release
cmake --build . --config Release
```

## CI/CD (GitHub Actions)

Проект настроен на автоматическую сборку при push'е. Конфигурация находится в `.github/workflows/build.yml`

## Версия OpenGL

Проект использует OpenGL 3.3+. Убедитесь, что ваша видеокарта поддерживает эту версию:

```cpp
// Проверяется при запуске приложения
std::cout << "OpenGL Version: " << glGetString(GL_VERSION) << std::endl;
```

Если видеокарта старше и поддерживает только OpenGL 2.1, используйте ветку `legacy-gl2` (если доступна).
