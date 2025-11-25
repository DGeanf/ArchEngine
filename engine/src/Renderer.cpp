
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include "Renderer.h"
#include <iostream>
#include <memory> // std::make_unique
//AÑADIDO: Incluir las cabeceras necesarias de GLM
#include <glm/glm.hpp>
#include <glm/gtx/string_cast.hpp>
#include <glm/gtc/matrix_transform.hpp> // Necesario para glm::ortho


// --- Definición de la macro de CMake ---
// Para asegurar que las rutas de los shaders son correctas.
#ifndef CMAKE_SOURCE_DIR_STR
    // Si no está definida por CMake (entorno de prueba), usamos una cadena vacía.
    #define CMAKE_SOURCE_DIR_STR ""
#endif

// Constructor: Inicializa IDs a 0 y puntero a nullptr
Renderer::Renderer()
    : m_VBO(0), m_VAO(0), m_Shader(nullptr),
      // Inicializamos las matrices con la matriz identidad (1.0f)
      m_ViewMatrix(1.0f), m_ProjectionMatrix(1.0f), m_ModelMatrix(1.0f) {}

// Destructor
Renderer::~Renderer() {
    // Liberar recursos de GPU
    if (m_VBO) glDeleteBuffers(1, &m_VBO);
    if (m_VAO) glDeleteVertexArrays(1, &m_VAO);
    // m_Shader se libera automáticamente gracias a unique_ptr. ¡Excelente!
}

bool Renderer::Init(GLADloadproc loadProc) {
    // 1. Inicializar GLAD (debe ser lo primero)
    if (!gladLoadGLLoader(loadProc)) {
        std::cerr << "ERROR: Fallo al inicializar GLAD." << std::endl;
        return false;
    }

    // Opcional: Configura el viewport inicial
    glViewport(0, 0, 800, 600);
    std::cout << "OpenGL Version: " << glGetString(GL_VERSION) << std::endl;

    // Habilitar la prueba de profundidad (Z-Buffer)
    // CRUCIAL para el renderizado 3D: asegura que los objetos más cercanos
    // se dibujen sobre los objetos más lejanos.
    glEnable(GL_DEPTH_TEST);

    // 2. Crear shader con std::make_unique
    // Usamos CMAKE_SOURCE_DIR_STR para la ruta robusta
    try {
        std::string vertPath = std::string(CMAKE_SOURCE_DIR_STR) + "/assets/shaders/triangle.vert";
        std::string fragPath = std::string(CMAKE_SOURCE_DIR_STR) + "/assets/shaders/triangle.frag";
        m_Shader = std::make_unique<Shader>(vertPath.c_str(), fragPath.c_str());
    } catch (const std::exception& e)
    {
        std::cerr << "ERROR: Excepcion al cargar shaders: " << e.what() << std::endl;
        m_Shader.reset();
        return false;
    }

    // 4. Configurar la geometría
    setupTriangle();

    // 4. Inicializar la matriz de modelo
    // Trasladamos el triángulo 2 unidades en Z negativo.
    // Esto lo coloca delante de la posición inicial de la cámara (0,0,3) para que sea visible.
    m_ModelMatrix = glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, 0.0f, -2.0f));

    return true;
}

/**
 * @brief Recibe las matrices de la cámara desde main.cpp y las almacena.
 */
void Renderer::SetCameraMatrices(const glm::mat4& view, const glm::mat4& projection) {
    m_ViewMatrix = view;
    m_ProjectionMatrix = projection;
}

void Renderer::Draw() const {
    // Comando de limpieza de buffer
    glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
    // Limpia el color y el Z-Buffer
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    if (m_Shader) {
        m_Shader->use();
        // 2. Enviar las matrices de transformación al shader
        // La transformación final es: Projection * View * Model
        m_Shader->SetMat4("model", m_ModelMatrix);
        m_Shader->SetMat4("view", m_ViewMatrix);
        m_Shader->SetMat4("projection", m_ProjectionMatrix);
    }

#ifdef DEBUG_RENDERER
    std::cout << "Model Matrix:\n" << glm::to_string(m_ModelMatrix) << std::endl;
    std::cout << "View Matrix:\n" << glm::to_string(m_ViewMatrix) << std::endl;
    std::cout << "Projection Matrix:\n" << glm::to_string(m_ProjectionMatrix) << std::endl;
#endif

    // Dibujar el triángulo
    glBindVertexArray(m_VAO);
    glDrawArrays(GL_TRIANGLES, 0, 3);
    glBindVertexArray(0);
}

void Renderer::SetViewport(int width, int height) {
    // Llama a la función de OpenGL para cambiar el tamaño del área de renderizado
    glViewport(0, 0, width, height);

}

void Renderer::setupTriangle() {
    // Vértices del triángulo (ligeramente ajustados para mayor claridad visual)
    float vertices[] = {
        // Posición (x, y, z)
         0.0f,  0.5f, 0.0f, // Arriba centro
        -0.5f, -0.5f, 0.0f, // Izquierda abajo
         0.5f, -0.5f, 0.0f  // Derecha abajo
   };

    glGenVertexArrays(1, &m_VAO);
    glGenBuffers(1, &m_VBO);

    glBindVertexArray(m_VAO);
    glBindBuffer(GL_ARRAY_BUFFER, m_VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    // Mapeo del atributo 0 (aPos en el Vertex Shader)
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    // Desvincular VAO (importante para evitar cambios accidentales)
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);
}