#version 130
// ===========================================================================
//  SOMBREADO DE PHONG - Fragment Shader
// ---------------------------------------------------------------------------
//  Un fragment shader se ejecuta una vez por cada PIXEL que ocupa un triangulo.
//
//  Aqui se calcula la luz para CADA PIXEL, usando la normal interpolada que
//  llega del vertex shader. Es el sombreado mas costoso, pero el mas suave, y
//  los brillos (especular) se ven pequenos y nitidos aunque caigan en mitad
//  de un triangulo grande.
// ===========================================================================

in vec3 v_Position;                 // Posicion del pixel vista desde la camara
in vec3 v_Normal;                   // Normal interpolada en este pixel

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

// ---------------------------------------------------------------------------
//  Modelo de iluminacion de Phong:  I = ambiente + difusa + especular
//  (explicado con detalle en GouraudVS.glsl; es el mismo codigo)
// ---------------------------------------------------------------------------
vec3 Iluminacion(vec3 P, vec3 N)
{
    N = normalize(N);                               // Al interpolar, la normal deja de medir 1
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
    // PHONG: la luz se calcula AQUI (en cada pixel)
    if (u_Unlit > 0)
        gl_FragColor = u_Color;                     // Objeto de ayuda: color plano
    else
        gl_FragColor = vec4(Iluminacion(v_Position, v_Normal), u_Color.a);
}
