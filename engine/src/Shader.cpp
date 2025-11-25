#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include "Shader.h"
#include <fstream>
#include <sstream>
#include <iostream>
#include <glm/gtc/type_ptr.hpp> // Necesario para 'value_ptr' en SetMat4

// --- Constructor ---
Shader::Shader(const std::string& vertexPath, const std::string& fragmentPath) {
    // 1. Recuperar el código fuente del shader
    std::string vertexCode;
    std::string fragmentCode;
    std::ifstream vShaderFile;
    std::ifstream fShaderFile;

    // Habilitar el lanzamiento de excepciones para verificar si la apertura falla
    vShaderFile.exceptions(std::ifstream::failbit | std::ifstream::badbit);
    fShaderFile.exceptions(std::ifstream::failbit | std::ifstream::badbit);
    try {
        // Abrir archivos y leer el contenido en streams
        vShaderFile.open(vertexPath);
        fShaderFile.open(fragmentPath);
        std::stringstream vShaderStream, fShaderStream;
        
        vShaderStream << vShaderFile.rdbuf();
        fShaderStream << fShaderFile.rdbuf();
        
        vShaderFile.close();
        fShaderFile.close();
        
        // Convertir stream a string
        vertexCode = vShaderStream.str();
        fragmentCode = fShaderStream.str();
    } catch (std::ifstream::failure& e) {
        std::cerr << "ERROR::SHADER::FILE_NOT_SUCCESFULLY_READ: " << vertexPath << " o " << fragmentPath << std::endl;
        std::cerr << "Error: " << e.what() << std::endl;
        this->ID = 0; // Marca el shader como fallido
        return;
    }
    const char* vShaderCode = vertexCode.c_str();
    const char* fShaderCode = fragmentCode.c_str();

    // 2. Compilar shaders
    unsigned int vertex, fragment;

    // a. Vertex Shader
    vertex = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vertex, 1, &vShaderCode, NULL);
    glCompileShader(vertex);
    checkCompileErrors(vertex, "VERTEX");

    // b. Fragment Shader
    fragment = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragment, 1, &fShaderCode, NULL);
    glCompileShader(fragment);
    checkCompileErrors(fragment, "FRAGMENT");

    // c. Programa de Shader (Enlace)
    ID = glCreateProgram();
    glAttachShader(ID, vertex);
    glAttachShader(ID, fragment);
    glLinkProgram(ID);
    checkCompileErrors(ID, "PROGRAM");

    // Eliminar los shaders individuales
    glDeleteShader(vertex);
    glDeleteShader(fragment);
}

// --- Destructor ---
Shader::~Shader() {
    glDeleteProgram(ID);
}

// --- Métodos Públicos ---

// Activa el programa de shader en el pipeline de renderizado
void Shader::use() const {
    glUseProgram(ID);
}

// Obtener la ubicación de un uniforme por nombre
int Shader::getUniformLocation(const std::string& name) const {
    // glGetUniformLocation busca la variable uniforme dentro del programa de shader
    return glGetUniformLocation(ID, name.c_str());
}

// Envía un booleano (mapeado a un entero) a la GPU
void Shader::SetBool(const std::string& name, bool value) const {
    glUniform1i(getUniformLocation(name), (int)value);
}

// Envía un entero a la GPU
void Shader::SetInt(const std::string& name, int value) const {
    glUniform1i(getUniformLocation(name), value);
}

// Envía un float a la GPU
void Shader::SetFloat(const std::string& name, float value) const {
    glUniform1f(getUniformLocation(name), value);
}

// Envía una matriz 4x4 a la GPU (CRUCIAL para transformaciones)
void Shader::SetMat4(const std::string& name, const glm::mat4& mat) const {
    // glUniformMatrix4fv envía una matriz 4x4 de punto flotante
    // Usamos glm::value_ptr para convertir la matriz de GLM a un puntero de datos de C++
    glUniformMatrix4fv(getUniformLocation(name), 1, GL_FALSE, glm::value_ptr(mat));
}

// --- Verificación de Errores ---
void Shader::checkCompileErrors(unsigned int shader, std::string type) {
    int success;
    char infoLog[1024];
    if (type != "PROGRAM") {
        glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
        if (!success) {
            glGetShaderInfoLog(shader, 1024, NULL, infoLog);
            std::cerr << "ERROR::SHADER_COMPILATION_ERROR (" << type << "):\n" << infoLog << "\n -- --------------------------------------------------- -- " << std::endl;
        }
    } else {
        glGetProgramiv(shader, GL_LINK_STATUS, &success);
        if (!success) {
            glGetProgramInfoLog(shader, 1024, NULL, infoLog);
            std::cerr << "ERROR::PROGRAM_LINKING_ERROR (" << type << "):\n" << infoLog << "\n -- --------------------------------------------------- -- " << std::endl;
        }
    }
}