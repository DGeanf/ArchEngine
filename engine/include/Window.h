#pragma once

#include <GLFW/glfw3.h>
#include <string>

// Forward declaration para evitar incluir Renderer.h aquí
class Renderer;

class Window {
public:
    Window();
    ~Window();

    // Inicialización de GLFW y creación de la ventana
    bool Init(int width, int height, const char* title);

    // Indica si la ventana debe cerrarse (bucle principal)
    bool ShouldClose() const;

    // Intercambia los buffers de la ventana
    void SwapBuffers() const;

    // Cierra GLFW y limpia recursos
    void Shutdown();

    // Asocia un Renderer a esta ventana (para callbacks)
    void SetRenderer(Renderer* renderer);

    // Acceso al puntero interno de GLFW (útil para otros callbacks)
    GLFWwindow* GetGLFWwindow() const { return m_Window; }

private:
    GLFWwindow* m_Window;   // Puntero a la ventana de GLFW
    Renderer* m_Renderer;   // Referencia al Renderer (no es dueño)

    // Almacena el numerador (ancho) y denominador (alto) del aspecto.
    int m_AspectNum;
    int m_AspectDen;

    // Callback estático de GLFW para manejar el redimensionamiento
    static void FramebufferSizeCallback(GLFWwindow* window, int width, int height);
};
