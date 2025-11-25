# 1. Configuraciones Base
cmake_minimum_required(VERSION 3.10)
project(ArchEngine VERSION 1.0.0 LANGUAGES CXX C)

# Habilitar C++17 o una versión moderna
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# ----------------------------------------------------
# CONFIGURACIÓN DE DEPENDENCIAS EXTERNAS
# ----------------------------------------------------

# 1. Integra GLFW: Le dice a CMake que procese el CMakeLists.txt interno de GLFW.
add_subdirectory(external/glfw)

# ----------------------------------------------------
# 2. CONFIGURACIÓN DE GLAD (Librería Externa)
# ----------------------------------------------------

# Usamos ${CMAKE_SOURCE_DIR} para apuntar a la raíz del proyecto (ArchEngine/)
set(GLAD_ROOT_DIR ${CMAKE_SOURCE_DIR}/external/glad)

# 2.1. Crear la librería estática de GLAD
# Compila glad.c para generar el código cargador.
add_library(Glad_lib STATIC
        ${GLAD_ROOT_DIR}/src/glad.c
)

target_include_directories(Glad_lib PRIVATE
        ${GLAD_ROOT_DIR}/include
)
# ----------------------------------------------------
# 3. CONFIGURACIÓN DEL CÓDIGO DEL MOTOR
# ----------------------------------------------------

# 3.1. Definir los archivos fuente de tu motor
# **NOTA:** Reemplaza los archivos de ejemplo con los que usarás (ej. Main.cpp, Renderer.cpp)
set(ENGINE_SOURCES
        engine/src/main.cpp
        engine/src/Renderer.cpp
        engine/src/Window.cpp
        engine/src/Shader.cpp
        engine/src/Camera.cpp
        # Añade aquí todos tus archivos .cpp del motor
)

# 3.2. Crear el ejecutable de tu motor
add_executable(ArchEngine ${ENGINE_SOURCES})

# ----------------------------------------------------
# 4. ENLACE DE DEPENDENCIAS (Inclusión y Linkeo)
# ----------------------------------------------------

# 4.1. Directorios de Inclusión
# Le dice al compilador dónde buscar los archivos .h.
target_include_directories(ArchEngine PRIVATE
        ${GLAD_ROOT_DIR}/include        # Headers de GLAD (para #include <glad/glad.h>)
        ${CMAKE_SOURCE_DIR}/external/glfw/include # <-- Asegura que tu código encuentre GLFW/glfw3.h
        ${CMAKE_SOURCE_DIR}/external/glm
        ${CMAKE_SOURCE_DIR}/engine/include
)

# 4.2. Enlace de Librerías (Linkeo)
# Conecta el código compilado de tu motor con las librerías necesarias.
target_link_libraries(ArchEngine PRIVATE
        Glad_lib            # Conecta el cargador de OpenGL
        glfw                # Debes haber definido GLFW previamente (con find_package o add_subdirectory)
        opengl32              # Enlaza con la implementación de OpenGL del sistema operativo
        gdi32               # Librerías necesarias para el sistema de ventanas
)

add_definitions(-DCMAKE_SOURCE_DIR_STR="${CMAKE_SOURCE_DIR}")

# ⭐ NUEVO: Define la macro DEBUG_CAMERA para activar las impresiones en Camera.cpp
add_compile_definitions(DEBUG_CAMERA)
add_compile_definitions(DEBUG_RENDERER)
add_compile_definitions(GLM_ENABLE_EXPERIMENTAL)

# Opcional: Instalar el ejecutable (si lo deseas)
install(TARGETS ArchEngine DESTINATION bin)