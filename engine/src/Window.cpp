#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include "Window.h"
#include "Renderer.h"   // Aquí sí incluimos Renderer
#include <iostream>

// Constructor: Inicialización de miembros.
// ⭐ CAMBIO: Inicialización de los nuevos miembros de Aspect Ratio.
Window::Window() : m_Window(nullptr), m_Renderer(nullptr), m_AspectNum(0), m_AspectDen(0) {}

Window::~Window() {
    Shutdown();
}

bool Window::Init(int width, int height, const char* title) {
    if (!glfwInit()) {
        std::cerr << "ERROR: Fallo al inicializar GLFW." << std::endl;
        return false;
    }

    // Configuración de versión de OpenGL (3.3 Core Profile)
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    m_Window = glfwCreateWindow(width, height, title, nullptr, nullptr);
    if (!m_Window) {
        std::cerr << "ERROR: Fallo al crear la ventana de GLFW." << std::endl;
        glfwTerminate();
        return false;
    }

    glfwMakeContextCurrent(m_Window);

    // ⭐ NUEVO: 1. Almacenar los valores iniciales para la relación de aspecto
    m_AspectNum = width;
    m_AspectDen = height;

    // ⭐ CRUCIAL: 2. Aplicar la restricción del Aspect Ratio de GLFW
    // Esto impide que el usuario arrastre la ventana de forma que cambie
    // la proporción ancho/alto (ej. si es 800x600, siempre será 4:3).
    glfwSetWindowAspectRatio(m_Window, m_AspectNum, m_AspectDen);


    // Asociar esta instancia al puntero de usuario de GLFW
    glfwSetWindowUserPointer(m_Window, this);

    // Registrar el callback de resize
    glfwSetFramebufferSizeCallback(m_Window, FramebufferSizeCallback);

    return true;
}

void Window::SetRenderer(Renderer* renderer) {
    m_Renderer = renderer;
}

void Window::FramebufferSizeCallback(GLFWwindow* window, int width, int height) {
    // Recuperar la instancia de Window asociada
    Window* instance = static_cast<Window*>(glfwGetWindowUserPointer(window));
    if (instance && instance->m_Renderer) {
        // Llamar al método SetViewport del Renderer
        instance->m_Renderer->SetViewport(width, height);
    }
}

bool Window::ShouldClose() const {
    return glfwWindowShouldClose(m_Window);
}

void Window::SwapBuffers() const {
    glfwSwapBuffers(m_Window);
}

void Window::Shutdown() {
    if (m_Window) {
        glfwDestroyWindow(m_Window);
        m_Window = nullptr;
    }
    glfwTerminate();
}
