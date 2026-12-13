#version 130
// ===========================================================================
//  SOMBREADO DE PHONG - Vertex Shader
// ---------------------------------------------------------------------------
//  Un vertex shader se ejecuta una vez por cada VERTICE del modelo.
//
//  En Phong la luz NO se calcula aqui. Este shader solo pasa al fragment
//  shader la posicion y la normal de cada vertice. La tarjeta grafica las
//  mezcla (interpola) para cada pixel del triangulo, y es el fragment shader
//  el que calcula la luz en cada pixel con su propia normal.
// ===========================================================================

in vec4 a_Position;                 // Posicion del vertice en el modelo
in vec3 a_Normal;                   // Normal del vertice

uniform mat4 u_ProjectionMatrix;    // Matriz Projection
uniform mat4 u_MVMatrix;            // Matriz View * Model

out vec3 v_Position;                // Posicion vista desde la camara (se interpola)
out vec3 v_Normal;                  // Normal vista desde la camara (se interpola)

void main()
{
    vec4 P = u_MVMatrix * a_Position;
    v_Position  = vec3(P);
    v_Normal    = mat3(u_MVMatrix) * a_Normal;      // Valido porque los objetos se escalan igual en X, Y y Z
    gl_Position = u_ProjectionMatrix * P;           // Posicion final en pantalla
}
