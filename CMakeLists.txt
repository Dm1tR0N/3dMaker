cmake_minimum_required(VERSION 3.15)
project(3dMaker VERSION 0.1.0 LANGUAGES CXX)

# C++ стандарт
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_FLAGS_DEBUG "-g -O0 -DDEBUG")
set(CMAKE_CXX_FLAGS_RELEASE "-O3 -DNDEBUG")

# Папка для бинарников
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

# ============================================================================
# ВНЕШНИЕ БИБЛИОТЕКИ
# ============================================================================

# GLFW (Окно и ввод)
include(FetchContent)
FetchContent_Declare(
    glfw
    URL https://github.com/glfw/glfw/releases/download/3.3.8/glfw-3.3.8.zip
)
FetchContent_MakeAvailable(glfw)

# OpenGL
find_package(OpenGL REQUIRED)

# Добавляем пути к заголовочным файлам
set(GLAD_INCLUDE_DIR "${CMAKE_SOURCE_DIR}/libs/glad")
set(GLM_INCLUDE_DIR "${CMAKE_SOURCE_DIR}/libs/glm")
set(IMGUI_DIR "${CMAKE_SOURCE_DIR}/libs/imgui")

# Проверяем наличие необходимых файлов
if(NOT EXISTS "${GLAD_INCLUDE_DIR}/glad.h")
    message(WARNING "glad.h не найден. Скачиваем...")
    file(DOWNLOAD 
        "https://raw.githubusercontent.com/Dav1d23/glad/master/include/glad/glad.h"
        "${GLAD_INCLUDE_DIR}/glad.h"
    )
endif()

if(NOT EXISTS "${GLM_INCLUDE_DIR}/glm/glm.hpp")
    message(WARNING "GLM не найден. Скачиваем...")
    file(DOWNLOAD 
        "https://github.com/g-truc/glm/releases/download/0.9.9.8/glm-0.9.9.8.zip"
        "/tmp/glm.zip"
    )
    execute_process(COMMAND ${CMAKE_COMMAND} -E tar xzf /tmp/glm.zip -C "${CMAKE_SOURCE_DIR}/libs")
endif()

# ============================================================================
# ИСХОДНЫЕ ФАЙЛЫ
# ============================================================================

set(SOURCES
    src/main.cpp
    
    # Core
    src/core/transform.cpp
    src/core/mesh.cpp
    src/core/scene_object.cpp
    src/core/scene_graph.cpp
    src/core/camera.cpp
    
    # Graphics
    src/graphics/shader.cpp
    src/graphics/renderer.cpp
    src/graphics/primitives.cpp
    
    # Input
    src/input/input_manager.cpp
    
    # Utils
    src/utils/math_helper.cpp
)

set(HEADERS
    # Core
    src/core/transform.h
    src/core/mesh.h
    src/core/scene_object.h
    src/core/scene_graph.h
    src/core/camera.h
    
    # Graphics
    src/graphics/shader.h
    src/graphics/renderer.h
    src/graphics/primitives.h
    
    # Input
    src/input/input_manager.h
    
    # Utils
    src/utils/math_helper.h
)

# ============================================================================
# ИСПОЛНЯЕМЫЙ ФАЙЛ
# ============================================================================

add_executable(3dMaker ${SOURCES} ${HEADERS})

# Подключаем заголовочные файлы
target_include_directories(3dMaker PRIVATE
    ${CMAKE_SOURCE_DIR}/src
    ${GLAD_INCLUDE_DIR}
    ${GLM_INCLUDE_DIR}
    ${IMGUI_DIR}
)

# Линкуем библиотеки
target_link_libraries(3dMaker PRIVATE
    OpenGL::OpenGL
    glfw
)

# ============================================================================
# КОПИРОВАНИЕ РЕСУРСОВ
# ============================================================================

# Копируем шейдеры в выходную папку
add_custom_command(TARGET 3dMaker POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
    ${CMAKE_SOURCE_DIR}/shaders
    ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/shaders
    COMMENT "Copying shaders..."
)

# Копируем ассеты
add_custom_command(TARGET 3dMaker POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
    ${CMAKE_SOURCE_DIR}/assets
    ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/assets
    COMMENT "Copying assets..."
)

# ============================================================================
# ОПЦИИ СБОРКИ
# ============================================================================

option(BUILD_DEBUG "Build with debug output" OFF)
if(BUILD_DEBUG)
    target_compile_definitions(3dMaker PRIVATE DEBUG_OUTPUT)
endif()

# ============================================================================
# СООБЩЕНИЕ О СБОРКЕ
# ============================================================================

message(STATUS "3dMaker v${PROJECT_VERSION}")
message(STATUS "Build type: ${CMAKE_BUILD_TYPE}")
message(STATUS "Compiler: ${CMAKE_CXX_COMPILER}")
message(STATUS "C++ Standard: ${CMAKE_CXX_STANDARD}")
