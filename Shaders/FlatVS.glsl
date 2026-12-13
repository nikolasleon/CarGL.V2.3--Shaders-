#version 130
// ===========================================================================
//  SOMBREADO PLANO - Vertex Shader
// ---------------------------------------------------------------------------
//  Un vertex shader se ejecuta una vez por cada VERTICE del modelo.
//
//  El calculo de la luz es EXACTAMENTE el mismo que en Gouraud (por vertice).
//  La unica diferencia es la palabra "flat" en la variable de salida v_Color:
//  le dice a la tarjeta grafica que NO mezcle (no interpole) los colores de
//  los tres vertices. En su lugar, todo el triangulo se pinta con el color de
//  UNO de sus vertices (el ultimo, llamado "provoking vertex").
//  Resultado: cada cara tiene un solo color y se ven las "facetas" del modelo.
//
//  "flat" necesita GLSL 1.30, por eso la primera linea es "#version 130".
// ===========================================================================

// ---- Datos de CADA vertice (llegan desde el programa en C++)
in vec4 a_Position;                 // Posicion del vertice en el modelo
in vec3 a_Normal;                   // Normal: hacia donde "mira" la superficie en ese punto

// ---- Datos iguales para todo el objeto (uniforms)
uniform mat4  u_ProjectionMatrix;   // Matriz Projection (tipo de proyeccion)
uniform mat4  u_MVMatrix;           // Matriz View * Model (coloca el objeto y aplica la camara)
uniform vec4  u_Color;              // Color plano (solo se usa en objetos sin iluminacion)
uniform int   u_Unlit;              // 1 = objeto de ayuda (marcador, ejes): no se ilumina

// ---- Material del objeto
uniform vec3  u_MatAmbient;         // ka: cuanta luz ambiental refleja
uniform vec3  u_MatDiffuse;         // kd: color mate del objeto
uniform vec3  u_MatSpecular;        // ks: color del brillo
uniform float u_Shininess;          // n : concentracion del brillo (alto = brillo pequeno)

// ---- Luces
uniform vec3  u_LightPos[3];        // Posicion de los 3 focos (ya en coordenadas de camara)
uniform float u_LightIntensity[3];  // Intensidad de cada foco (0 si esta apagado)
uniform float u_Ambient;            // Intensidad de la luz ambiental
uniform float u_AttScale;           // Corrige el zoom de la camara al medir distancias

flat out vec4 v_Color;              // "flat": este color NO se interpola

// ---------------------------------------------------------------------------
//  Modelo de iluminacion de Phong:  I = ambiente + difusa + especular
//  (explicado con detalle en GouraudVS.glsl; es el mismo codigo)
// ---------------------------------------------------------------------------
vec3 Iluminacion(vec3 P, vec3 N)
{
    N = normalize(N);
    vec3 V = normalize(-P);                         // Direccion hacia la camara
    vec3 color = u_Ambient * u_MatAmbient;          // Ambiente

    for (int i = 0; i < 3; i++) {
        vec3  Lv  = u_LightPos[i] - P;
        float d   = length(Lv) * u_AttScale;
        vec3  L   = normalize(Lv);                  // Direccion hacia el foco
        float att = 1.0 / (1.0 + 0.01 * d + 0.0002 * d * d);   // Atenuacion con la distancia

        float NL   = max(dot(N, L), 0.0);           // Difusa
        float spec = 0.0;
        if (NL > 0.0) {
            vec3 R = reflect(-L, N);                // Direccion de rebote de la luz
            spec = pow(max(dot(R, V), 0.0), u_Shininess);   // Especular (brillo)
        }
        color += u_LightIntensity[i] * att * (u_MatDiffuse * NL + u_MatSpecular * spec);
    }
    return color;
}

void main()
{
    vec3 P = vec3(u_MVMatrix * a_Position);
    vec3 N = mat3(u_MVMatrix) * a_Normal;

    if (u_Unlit > 0)
        v_Color = u_Color;
    else
        v_Color = vec4(Iluminacion(P, N), u_Color.a);

    gl_Position = u_ProjectionMatrix * vec4(P, 1.0);
}
