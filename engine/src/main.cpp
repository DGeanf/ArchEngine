// engine/src/Main.cpp
// Punto de entrada principal para el motor de gráficos.
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include "Window.h"
#include "Renderer.h"
#include "Camera.h"
#include <iostream>

// --- Variables Globales para la Cámara y el Tiempo ---

// Inicializa la cámara mirando hacia atrás desde (0, 0, 3)
// El vector WorldUp por defecto de la cámara es (0.0f, 1.0f, 0.0f)
Camera camera(glm::vec3(0.0f, 0.0f, 3.0f));

// Parámetros de la ventana (necesarios para el mouse look inicial)
const unsigned int SCR_WIDTH = 800;
const unsigned int SCR_HEIGHT = 600;

// Estado del ratón para evitar un salto inicial brusco
float lastX = (float)SCR_WIDTH / 2.0f;
float lastY = (float)SCR_HEIGHT / 2.0f;
bool firstMouse = true;

// Timing
float deltaTime = 0.0f;	// Tiempo entre el frame actual y el último
float lastFrame = 0.0f; // Tiempo del último frame

// --- Callbacks de Input ---

/**
 * @brief Callback de GLFW para manejar el movimiento del ratón.
 */
void mouse_callback(GLFWwindow* window, double xpos, double ypos)
{
    // Solo procesamos el movimiento si la ventana no ha capturado el ratón
    if (firstMouse)
    {
        lastX = (float)xpos;
        lastY = (float)ypos;
        firstMouse = false;
    }

    float xoffset = (float)xpos - lastX;
    // Invertido ya que las coordenadas Y van de abajo hacia arriba
    float yoffset = lastY - (float)ypos;
    lastX = (float)xpos;
    lastY = (float)ypos;

    camera.ProcessMouseMovement(xoffset, yoffset);
}

/**
 * @brief Callback de GLFW para manejar el scroll (Zoom/FOV).
 */
void scroll_callback(GLFWwindow* window, double xoffset, double yoffset)
{
    camera.ProcessMouseScroll((float)yoffset);
}


void processInput(GLFWwindow *window)
{
    // Cerrar con ESCAPE
    if(glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);

    // Movimiento de la cámara usando W, S, A, D
    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
        camera.ProcessKeyboard(FORWARD, deltaTime);
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
        camera.ProcessKeyboard(BACKWARD, deltaTime);
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
        camera.ProcessKeyboard(LEFT, deltaTime);
    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
        camera.ProcessKeyboard(RIGHT, deltaTime);

    // Movimiento vertical (arriba/abajo)
    if (glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS)
        camera.ProcessKeyboard(UP, deltaTime);
    if (glfwGetKey(window, GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS)
        camera.ProcessKeyboard(DOWN, deltaTime);
}

int main()
{
    // 1. DECLARACIÓN E INICIALIZACIÓN DE LA VENTANA
    Window myWindow;
    if (!myWindow.Init(SCR_WIDTH, SCR_HEIGHT, "ArchEngine"))
        return -1;

    // --- Configuración de Input ---
    // Captura el ratón para el modo FPS (el cursor desaparece)
    glfwSetInputMode(myWindow.GetGLFWwindow(), GLFW_CURSOR, GLFW_CURSOR_DISABLED);
    // Registra los callbacks
    glfwSetCursorPosCallback(myWindow.GetGLFWwindow(), mouse_callback);
    glfwSetScrollCallback(myWindow.GetGLFWwindow(), scroll_callback);

    // Activa V-Sync (sincronización vertical) para limitar FPS a la tasa de refresco del monitor.
    glfwSwapInterval(1);

    // 2. DECLARACIÓN E INICIALIZACIÓN DEL RENDERIZADOR (GLAD)
    // El contexto de OpenGL debe estar activo ANTES de llamar a gladLoadGLLoader().
    Renderer myRenderer;
    if (!myRenderer.Init((GLADloadproc)glfwGetProcAddress))
        return -1;

    // 3. CONEXIÓN DEL CALLBACK DE REDIMENSIONAMIENTO (Arquitectura Orientada a Objetos)
    // Usamos el metodo SetRenderer, que a su vez registra el callback
    // en la clase Window para llamar a Renderer::SetViewport.
    // ⚠️ ELIMINAMOS el callback lambda redundante.
    myWindow.SetRenderer(&myRenderer);

    // Configurar OpenGL para 3D (Z-Buffer)
    glEnable(GL_DEPTH_TEST);

    // 4. BUCLE PRINCIPAL DEL MOTOR (RENDER LOOP)
    while (!myWindow.ShouldClose())
    {
        // A. Cálculo de DeltaTime
        float currentFrame = (float)glfwGetTime();
        deltaTime = currentFrame - lastFrame;
        lastFrame = currentFrame;

        // A. Manejo de Eventos y Entrada
        glfwPollEvents();
        // Llama a la función para procesar la entrada de teclado (cerrar con ESC)
        processInput(myWindow.GetGLFWwindow());

        // C. Lógica de Renderizado

        // Obtener las matrices de la cámara
        glm::mat4 view = camera.GetViewMatrix();
        // La matriz de proyección depende del aspecto actual de la ventana
        int width, height;
        glfwGetFramebufferSize(myWindow.GetGLFWwindow(), &width, &height);
        float aspectRatio = (float)width / (float)height;
        glm::mat4 projection = camera.GetProjectionMatrix(aspectRatio);

        // Envía las matrices al renderizador para que las pase al shader
        myRenderer.SetCameraMatrices(view, projection);

        // D. Renderizado (limpieza de color y dibujo)
        myRenderer.Draw();

        // C. Sincronización
        myWindow.SwapBuffers();
    }

    // 5. LIMPIEZA
    myWindow.Shutdown();

    return 0;
}