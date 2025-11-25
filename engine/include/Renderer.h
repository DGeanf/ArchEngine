#pragma once

#include <memory>        // Para smart pointers
#include "Shader.h"      // Nuestro sistema de shaders
#include <glm/glm.hpp>

// Tipo de puntero de función requerido por GLAD
using GLADloadproc = void* (*)(const char* name);
using GLuint = unsigned int;

class Renderer {
public:
    Renderer();
    ~Renderer();

    // Inicializa GLAD, viewport, buffers y shaders
    bool Init(GLADloadproc loadProc);

    // Dibuja la escena actual
    void Draw() const;

    // Configura el viewport dinámicamente (ej. al cambiar tamaño de ventana)
    void SetViewport(int width, int height);

    /**
 * @brief Recibe las matrices de Vista y Proyección desde la cámara
 * para pasarlas al Vertex Shader.
 */
    void SetCameraMatrices(const glm::mat4& view, const glm::mat4& projection);

private:
    // IDs de objetos de GPU
    GLuint m_VBO; // Vertex Buffer Object
    GLuint m_VAO; // Vertex Array Object

    // Shader administrado con smart pointer (evita fugas de memoria)
    std::unique_ptr<Shader> m_Shader;

    // Matriz de Proyección (maneja el aspecto y evita el estiramiento)
    glm::mat4 m_ViewMatrix;       // Matriz de Vista (posición y orientación de la cámara)
    glm::mat4 m_ProjectionMatrix; // Matriz de Proyección (perspectiva o ortográfica)
    glm::mat4 m_ModelMatrix;      // Matriz de Modelo (posición del objeto en el mundo)

    // Configura la geometría inicial (ej. triángulo)
    void setupTriangle();


};
