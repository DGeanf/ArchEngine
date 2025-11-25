layout(location = 0) in vec3 aPos;

// Uniforms (Matrices 4x4)
uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;


void main() {
    // Multiplicamos el vector de posición por la matriz de proyección.
    // Esto realiza la corrección del aspecto (aspect ratio) y el mapeo al espacio
    // de clip (-1 a 1) para que el triángulo no se estire.
    // gl_Position = [PROJECTION MATRIX] * [VERTEX POSITION]
    // La transformación de coordenadas: clip_space = projection * view * model * local_space
    gl_Position = projection * view * model * vec4(aPos, 1.0);
}