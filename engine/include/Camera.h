#pragma once

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <vector>

// -------------------------------------------------------------
// 1. DEFINICIÓN DEL ENUM DE MOVIMIENTO
// -------------------------------------------------------------
enum Camera_Movement {
    FORWARD,
    BACKWARD,
    LEFT,
    RIGHT,
    UP,
    DOWN
};

// --- Valores predeterminados para la cámara ---
const float YAW         = -90.0f; // Inicia mirando hacia -Z
const float PITCH       = 0.0f;   // Sin rotación vertical inicial
const float SPEED       = 2.5f;   // Velocidad de movimiento
const float SENSITIVITY = 0.1f;   // Sensibilidad del ratón
const float ZOOM        = 45.0f;  // Campo de visión inicial (FOV)

class Camera {
public:
    // --- Vectores de la cámara ---
    glm::vec3 Position;
    glm::vec3 Front;
    glm::vec3 Up;
    glm::vec3 Right;
    glm::vec3 WorldUp;

    // --- Ángulos de Euler ---
    float Yaw;
    float Pitch;

    // --- Opciones de la cámara ---
    float MovementSpeed;
    float MouseSensitivity;
    float Zoom;

    // --- Constructores ---
    Camera(glm::vec3 position = glm::vec3(0.0f, 0.0f, 0.0f),
           glm::vec3 up = glm::vec3(0.0f, 1.0f, 0.0f),
           float yaw = YAW,
           float pitch = PITCH);

    Camera(float posX, float posY, float posZ,
           float upX, float upY, float upZ,
           float yaw, float pitch);

    // --- Métodos principales ---
    glm::mat4 GetViewMatrix() const;
    glm::mat4 GetProjectionMatrix(float aspectRatio) const;

    void ProcessKeyboard(Camera_Movement direction, float deltaTime);
    void ProcessMouseMovement(float xoffset, float yoffset, bool constrainPitch = true);
    void ProcessMouseScroll(float yoffset);

private:
    // --- Método auxiliar ---
    void updateCameraVectors();
};
