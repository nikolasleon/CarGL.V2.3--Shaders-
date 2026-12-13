#version 130
// ===========================================================================
//  SOMBREADO DE GOURAUD - Vertex Shader
// ---------------------------------------------------------------------------
//  Un vertex shader se ejecuta una vez por cada VERTICE del modelo.
//
//  En Gouraud la luz se calcula aqui, en cada vertice. Despues, al rellenar el
//  triangulo, la tarjeta grafica mezcla ("interpola") los colores de sus tres
//  vertices, asi que el color cambia suavemente de un vertice a otro.
//  Inconveniente: si un brillo cae en mitad de un triangulo grande, no se ve
//  bien, porque solo se calcula en las esquinas.
//
//  NOTA: el programa no usa tildes en los comentarios de los shaders porque
//  algunos drivers no aceptan caracteres especiales.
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

out vec4 v_Color;                   // Color resultante; se interpola dentro del triangulo

// ---------------------------------------------------------------------------
//  Modelo de iluminacion de Phong:  I = ambiente + difusa + especular
//    P = punto de la superficie, N = su normal (ambos en coordenadas de camara,
//        donde la camara esta en el origen (0,0,0)).
// ---------------------------------------------------------------------------
vec3 Iluminacion(vec3 P, vec3 N)
{
    N = normalize(N);                               // La normal debe medir 1
    vec3 V = normalize(-P);                         // V: direccion desde el punto hacia la camara

    // AMBIENTE: luz de relleno que llega igual a todas partes.
    // Sin ella, las zonas a las que no llega ningun foco se verian negras.
    vec3 color = u_Ambient * u_MatAmbient;

    // Se suma la aportacion de cada uno de los 3 focos
    for (int i = 0; i < 3; i++) {
        vec3  Lv  = u_LightPos[i] - P;              // Vector del punto al foco
        float d   = length(Lv) * u_AttScale;        // Distancia al foco
        vec3  L   = normalize(Lv);                  // L: direccion hacia el foco

        // ATENUACION: cuanto mas lejos esta el foco, menos ilumina
        float att = 1.0 / (1.0 + 0.01 * d + 0.0002 * d * d);

        // DIFUSA: maxima si la superficie mira directamente al foco (N y L iguales),
        // cero si esta de lado o de espaldas. dot(N,L) es el coseno del angulo entre ellos.
        float NL   = max(dot(N, L), 0.0);

        // ESPECULAR (el brillo): R es la direccion en la que "rebota" la luz, como en
        // un espejo. Si el rebote va hacia la camara (R parecido a V) se ve un brillo.
        // Por eso el brillo se mueve al mover la luz o la camara. La potencia
        // u_Shininess hace el brillo mas o menos concentrado.
        float spec = 0.0;
        if (NL > 0.0) {                             // Solo si la luz llega a esa cara
            vec3 R = reflect(-L, N);
            spec = pow(max(dot(R, V), 0.0), u_Shininess);
        }

        color += u_LightIntensity[i] * att * (u_MatDiffuse * NL + u_MatSpecular * spec);
    }
    return color;
}

void main()
{
    // Posicion y normal del vertice vistas desde la camara
    vec3 P = vec3(u_MVMatrix * a_Position);
    vec3 N = mat3(u_MVMatrix) * a_Normal;           // Valido porque los objetos se escalan igual en X, Y y Z

    // GOURAUD: la luz se calcula AQUI (en el vertice)
    if (u_Unlit > 0)
        v_Color = u_Color;                          // Objeto de ayuda: color plano
    else
        v_Color = vec4(Iluminacion(P, N), u_Color.a);

    // Posicion final en pantalla
    gl_Position = u_ProjectionMatrix * vec4(P, 1.0);
}
