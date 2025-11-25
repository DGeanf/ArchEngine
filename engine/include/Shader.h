#pragma once

#include <string>

// ⚠️ NECESARIO: Incluir GLM para el tipo de matriz 4x4 y vectores
#include <glm/glm.hpp> 

class Shader {
public:
    // ID del programa de shader de OpenGL (la referencia a la GPU)
    unsigned int ID;

    // Constructor: Carga y compila los shaders desde los archivos de ruta
    Shader(const std::string& vertexPath, const std::string& fragmentPath);
    
    // Destructor: Limpia los recursos de la GPU
    ~Shader();

    // Activa el shader para ser usado en el pipeline de renderizado
    void use() const;

    // -------------------------------------------------------------
    // Utilidades para enviar datos (uniformes) desde la CPU a la GPU
    // -------------------------------------------------------------
    
    // Configura un uniforme booleano
    void SetBool(const std::string& name, bool value) const;
    
    // Configura un uniforme entero
    void SetInt(const std::string& name, int value) const;
    
    // Configura un uniforme de punto flotante
    void SetFloat(const std::string& name, float value) const;
    
    // ⭐ CLAVE: Configura una matriz 4x4 (usada para transformaciones 3D)
    void SetMat4(const std::string& name, const glm::mat4& mat) const; 

private:
    // Función de ayuda para verificar errores de compilación y enlace
    void checkCompileErrors(unsigned int shader, std::string type);
    
    // Función de ayuda para obtener la ubicación de un uniforme en la GPU
    int getUniformLocation(const std::string& name) const;
};