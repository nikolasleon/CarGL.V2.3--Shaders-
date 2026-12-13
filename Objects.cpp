
/****************************************************************************************

    CarGL (Objects.cpp)

    Grado en Ingeniería Multimedia.
    Práctica de Gráficos por Computador.
    OpenGL con Shaders.
  ---------------------------------------------------------------------------------------

    2012 - 2022 (C) Juan Antonio Puchol García (puchol@dccia.ua.es)

    ¿QUÉ HAY EN ESTE FICHERO?
    -------------------------
    Aquí está casi toda la lógica de la práctica, repartida en tres clases:

      - TPrimitiva : un objeto de la escena (un banco, una casa, un coche...).
                     Sabe cargarse desde un .3ds, moverse (si es un coche) y dibujarse.
      - TEscena    : el "mundo". Guarda todos los objetos, la cámara, las luces y el
                     estado de OpenGL (z-buffer, culling...). Dibuja cada fotograma y
                     hace la selección de coches con el ratón.
      - TGui       : la interfaz (paneles de GLUI de la derecha y de abajo) y el ratón.

    RECORDATORIO: LAS TRES MATRICES
    -------------------------------
    Para que un vértice de un modelo acabe en la pantalla se multiplica por tres matrices:

        posición en pantalla = Projection * View * Model * vértice

      - Model      : coloca el objeto en el mundo (dónde está, cuánto está girado...).
                     Cada objeto tiene la suya.
      - View       : es la cámara. Expresa el mundo "visto desde" la cámara.
                     Es la misma para todos los objetos en un fotograma.
      - Projection : decide CÓMO se proyecta lo que ve la cámara (en perspectiva, de
                     forma paralela/ortográfica, oblicua...).

    En el código, View * Model se envía al shader como "ModelView" (u_MVMatrix) y
    Projection se envía aparte (u_ProjectionMatrix).

*****************************************************************************************/

#include "Objects.h"
#include <GL/glui.h>
#include <cstring>
#include <cmath>
#include <vector>

#include "load3ds.c"

//************************************************************** Valores iniciales

// Cámara libre al arrancar (o al pulsar "Resetear Posicion"):
//   - view_rotate_c   : matriz identidad 4x4, es decir, "sin rotación extra".
//   - view_position_c : la escena se desplaza 2 unidades hacia abajo y 45 hacia el
//                       fondo; dicho al revés: la cámara queda 45 unidades delante del
//                       origen y un poco elevada, así se ve toda la ciudad.
float view_rotate_c[16] = { 1,0,0,0, 0,1,0,0, 0,0,1,0, 0,0,0,1 };
float view_position_c[3] = { 0.0, -2.0, -45.0 };

// Colores por defecto: [0] = color principal, [1] = color secundario (R, G, B, Alfa)
float coloresc_c[2][4] = { {0.8, 0.5, 0.0, 1.0}, {0.5, 0.5, 0.5, 1.0}}; // Coche: carrocería naranja, ruedas gris
float coloresr_c[2][4] = { {0.3, 0.3, 0.3, 1.0}, {1.0, 1.0, 1.0, 1.0}}; // Resto de objetos

// Los 3 focos de luz puntuales. Cada fila es la posición (x, y, z) de un foco en el
// mundo. Están repartidos para iluminar la escena desde distintos lados; el tercero
// está bajo y cerca de los coches para que se vean bien sus brillos.
float luz_posicion_c[NUM_LUCES][3] = { {-30.0f, 40.0f,  20.0f},
                                       { 30.0f, 35.0f, -25.0f},
                                       {  0.0f, 12.0f, -28.0f} };
// Intensidad inicial de cada foco (0 = apagado del todo, 1 = normal, 2 = muy fuerte)
float luz_intensidad_c[NUM_LUCES]  = { 1.0f, 0.8f, 0.7f };

// "Límites establecidos" para mover los focos desde la interfaz: en X y Z pueden ir
// de -60 a 60 (la ciudad mide unas 60 x 60 unidades) y en Y de 0 (suelo) a 80.
#define LUZ_LIMITE_XZ   60.0f
#define LUZ_LIMITE_Y_MIN 0.0f
#define LUZ_LIMITE_Y_MAX 80.0f

//************************************************************** Materiales
/*
    Un material dice cómo responde una superficie a la luz. Tiene 4 propiedades:

      - ambient  (ka): qué parte de la luz ambiental refleja (la luz "de relleno" que
                       llega por igual a todas partes).
      - diffuse  (kd): el color "de verdad" del objeto cuando le da la luz de lado.
                       Es la luz que rebota en todas direcciones (aspecto mate).
      - specular (ks): el color e intensidad del BRILLO (el reflejo blanco que se ve en
                       un objeto pulido y que se mueve si mueves la cámara o la luz).
      - shininess (n): lo CONCENTRADO que es el brillo. Un número alto (p. ej. 80) da
                       un punto pequeño y nítido (cromo, pintura); uno bajo (p. ej. 5)
                       da un brillo grande y difuso (casi mate).

    Los valores salen de la tabla de la presentación:
        http://devernay.free.fr/cours/opengl/materials.html
    La tabla da shininess entre 0 y 1, así que se multiplica por 128 (convenio de
    OpenGL) para obtener el exponente n.

    Los dos primeros materiales son especiales ("usaColor = true"): en vez de tener
    un color fijo, toman el color propio del objeto. Así el color de la carrocería se
    puede elegir libremente y el material solo decide si brilla mucho o poco.
*/
TMaterial materiales[NUM_MATERIALES] = {
//    nombre             ambient (ka)                   diffuse (kd)                     specular (ks)                      n       usaColor
    { "Mate (color)",    {1.0f, 1.0f, 1.0f},            {1.0f, 1.0f, 1.0f},              {0.05f, 0.05f, 0.05f},            5.0f,    true  },
    { "Pintura (color)", {1.0f, 1.0f, 1.0f},            {1.0f, 1.0f, 1.0f},              {0.9f, 0.9f, 0.9f},               80.0f,   true  },
    { "Oro",             {0.24725f, 0.1995f, 0.0745f},  {0.75164f, 0.60648f, 0.22648f},  {0.628281f, 0.555802f, 0.366065f}, 51.2f,  false },
    { "Plata",           {0.19225f, 0.19225f, 0.19225f},{0.50754f, 0.50754f, 0.50754f},  {0.508273f, 0.508273f, 0.508273f}, 51.2f,  false },
    { "Cromo",           {0.25f, 0.25f, 0.25f},         {0.4f, 0.4f, 0.4f},              {0.774597f, 0.774597f, 0.774597f}, 76.8f,  false },
    { "Bronce",          {0.2125f, 0.1275f, 0.054f},    {0.714f, 0.4284f, 0.18144f},     {0.393548f, 0.271906f, 0.166721f}, 25.6f,  false },
    { "Cobre",           {0.19125f, 0.0735f, 0.0225f},  {0.7038f, 0.27048f, 0.0828f},    {0.256777f, 0.137622f, 0.086014f}, 12.8f,  false },
    { "Rubi",            {0.1745f, 0.01175f, 0.01175f}, {0.61424f, 0.04136f, 0.04136f},  {0.727811f, 0.626959f, 0.626959f}, 76.8f,  false },
    { "Esmeralda",       {0.0215f, 0.1745f, 0.0215f},   {0.07568f, 0.61424f, 0.07568f},  {0.633f, 0.727811f, 0.633f},       76.8f,  false },
    { "Jade",            {0.135f, 0.2225f, 0.1575f},    {0.54f, 0.89f, 0.63f},           {0.316228f, 0.316228f, 0.316228f}, 12.8f,  false },
    { "Obsidiana",       {0.05375f, 0.05f, 0.06625f},   {0.18275f, 0.17f, 0.22525f},     {0.332741f, 0.328634f, 0.346435f}, 38.4f,  false },
    { "Perla",           {0.25f, 0.20725f, 0.20725f},   {1.0f, 0.829f, 0.829f},          {0.296648f, 0.296648f, 0.296648f}, 11.264f,false },
    { "Turquesa",        {0.1f, 0.18725f, 0.1745f},     {0.396f, 0.74151f, 0.69102f},    {0.297254f, 0.30829f, 0.306678f},  12.8f,  false },
    { "Plastico negro",  {0.0f, 0.0f, 0.0f},            {0.01f, 0.01f, 0.01f},           {0.5f, 0.5f, 0.5f},                32.0f,  false },
    { "Laton",           {0.329412f, 0.223529f, 0.027451f},{0.780392f, 0.568627f, 0.113725f},{0.992157f, 0.941176f, 0.807843f}, 27.9f, false },
};

//************************************************************** Variables de clase

// Una única escena y una única interfaz para todo el programa
TEscena escena;
TGui    gui;

//************************************************************** Clase TPrimitiva

/****************************************************************************************
    Constructor: crea un objeto y carga su modelo 3D.

      DL : identificador de la instancia. En los coches es MUY importante: es el
           número que se escribe en el stencil buffer para poder seleccionarlos con
           el ratón (coche 1 -> 1, coche 2 -> 2).
      t  : tipo de objeto (ARCO_ID, BANCO_ID, COCHE_ID...). Decide qué fichero .3ds
           se carga, de qué color es y qué material tiene.

    La posición concreta de cada objeto NO se pone aquí, sino en CrearEscenario().
*****************************************************************************************/
TPrimitiva::TPrimitiva(int DL, int t)
{
    ID   = DL;
    tipo = t;

    // Estado neutro: en el origen, sin girar y a tamaño real
    tx = ty = tz = 0;
    sx = sy = sz = 1;
    rx = ry = rz = 0;
    rr = gc = gr = 0;       // Solo tienen sentido en los coches (ver Objects.h)

    material  = MAT_MATE;   // Por defecto los objetos son mates con su propio color
    material1 = MAT_MATE;

    modelo0 = modelo1 = NULL;
    num_vertices0 = num_vertices1 = 0;

    memcpy(colores, coloresr_c, 8*sizeof(float));

    // Para los objetos normales solo cambian el fichero, el color y a veces el material
    const char *fichero = NULL;
    float r = 0.5f, g = 0.5f, b = 0.5f;

	switch (tipo) {
		case ARCO_ID:   fichero = "../../Modelos/ARCO.3ds";   r = 0.85f; g = 0.80f; b = 0.70f; break; // Piedra
		case BANCO_ID:  fichero = "../../Modelos/BANCO.3ds";  r = 0.55f; g = 0.35f; b = 0.20f; break; // Madera
		case CALLE_ID:  fichero = "../../Modelos/CALLE.3ds";  r = 0.40f; g = 0.40f; b = 0.42f; break; // Asfalto
		case CASA1_ID:  fichero = "../../Modelos/CASA1.3ds";  r = 0.85f; g = 0.55f; b = 0.40f; break; // Teja / ladrillo
		case CASA2_ID:  fichero = "../../Modelos/CASA2.3ds";  r = 0.95f; g = 0.85f; b = 0.60f; break; // Amarillo claro
		// A algunos objetos se les asigna un material de la tabla para que se vea que
		// cada material reacciona a la luz de forma distinta (requisito 1.14):
		case FAROLA_ID: fichero = "../../Modelos/FAROLA.3ds"; r = 0.15f; g = 0.15f; b = 0.18f;
		                material = MAT_BRONCE; break;                                                   // Farolas de bronce
		case MESA_ID:   fichero = "../../Modelos/MESA.3ds";   r = 0.65f; g = 0.45f; b = 0.25f; break; // Madera clara
		case PLAZA_ID:  fichero = "../../Modelos/PLAZA.3ds";  r = 0.90f; g = 0.90f; b = 0.85f; break; // Piedra blanca
		case RUEDA_ID:  fichero = "../../Modelos/RUEDA.3ds";  r = 0.10f; g = 0.10f; b = 0.10f; break; // Neumático
		case TEATRO_ID: fichero = "../../Modelos/TEATRO.3ds"; r = 0.70f; g = 0.20f; b = 0.20f;
		                material = MAT_RUBI; break;                                                     // Teatro de rubí
		case VAYA_ID:   fichero = "../../Modelos/VAYA.3ds";   r = 0.20f; g = 0.50f; b = 0.20f;
		                material = MAT_JADE; break;                                                     // Vallas de jade
		case TEMPLO_ID: fichero = "../../Modelos/TEMPLO.3ds"; r = 0.95f; g = 0.95f; b = 0.90f;
		                material = MAT_PERLA; break;                                                    // Templo de perla

		case COCHE_ID: { // Creación del coche
		    tx = -2.0;
		    ty =  0.0;
		    tz =  0.0;

		    memcpy(colores, coloresc_c, 8*sizeof(float));
		    material  = MAT_PINTURA;     // Carrocería: pintura brillante con color personalizable
		    material1 = MAT_PLATA;       // Ruedas: plata (así se aprecia cómo ruedan)

            //************************ Cargar modelos 3ds ***********************************
            // El coche usa DOS modelos: la carrocería (modelo0) y UNA rueda (modelo1).
            // La rueda se dibuja 4 veces, cada una con su propia matriz Model.
            // Formato: 8 floats por vértice (x, y, z, A, B, C, u, v)
            //          posición (x,y,z), normal (A,B,C), coordenadas de textura (u,v)
            modelo0 = Load3DS("../../Modelos/COCHE.3ds", &num_vertices0);
            modelo1 = Load3DS("../../Modelos/RUEDA.3ds", &num_vertices1);
            return;
		}
	} // switch

	colores[0][0] = r;
	colores[0][1] = g;
	colores[0][2] = b;

	if (fichero)
        modelo0 = Load3DS(fichero, &num_vertices0);
}

/****************************************************************************************
    Matriz Model del coche = Trasladar(tx, ty, tz) * Rotar(gc alrededor del eje Y)

    Se lee de derecha a izquierda: primero se gira el coche sobre sí mismo (gc) y
    después se lleva a su sitio (tx, ty, tz).

    Todas las piezas del coche (carrocería y las 4 ruedas) parten de esta matriz, de
    modo que si el coche gira, todas sus piezas giran con él automáticamente
    ("transformación jerárquica": las ruedas son "hijas" del coche).
*****************************************************************************************/
glm::mat4 TPrimitiva::MatrizCoche()
{
    glm::mat4 m = glm::mat4(1.0f);                                  // Matriz identidad (no hace nada)
    m = glm::translate(m, glm::vec3(tx, ty, tz));                   // Llevar al sitio
    m = glm::rotate(m, glm::radians(gc), glm::vec3(0, 1, 0));       // Girar sobre el eje vertical
    return m;
}

/****************************************************************************************
    Hace avanzar (desp > 0) o retroceder (desp < 0) el coche.

    IDEA (modelo de "bicicleta", como un coche de verdad):
      - El eje TRASERO no gira: siempre avanza en línea recta hacia donde mira el coche.
      - Las ruedas DELANTERAS están giradas un ángulo gr. Al avanzar, eso hace que el
        coche vaya cambiando de orientación (gc). Cuanto más giradas estén las ruedas
        y más corto sea el coche, más cerrada es la curva:

              cambio de gc = desp * tan(gr) / batalla      (batalla = distancia entre ejes)

      - Si gr = 0, tan(0) = 0 y el coche va recto.

    DIRECCIÓN DE AVANCE: con orientación gc, el coche mira hacia
              f = (sin(gc), 0, cos(gc))
    Comprobación: gc = 0º -> f = (0,0,1), avanza hacia +Z; gc = 90º -> f = (1,0,0), hacia +X.

    RODAMIENTO: una rueda de radio r que recorre una distancia d gira d / r radianes
    (como cuando haces rodar una moneda). Así las ruedas giran exactamente lo que
    avanza el coche, sin "patinar".
*****************************************************************************************/
void TPrimitiva::Avanzar(float desp)
{
    const float batalla = COCHE_EJE_DELANTERO_Z - COCHE_EJE_TRASERO_Z;   // distancia entre ejes

    // 1) ¿Dónde está ahora el centro del eje trasero en el mundo?
    //    En el coche está en (0, 0, COCHE_EJE_TRASERO_Z). Girar el punto (0, z) un
    //    ángulo gc da (z*sin(gc), z*cos(gc)); después se suma la posición del coche.
    float gcRad = glm::radians(gc);         // sin() y cos() trabajan en radianes, no en grados
    float ex = tx + COCHE_EJE_TRASERO_Z * sin(gcRad);
    float ez = tz + COCHE_EJE_TRASERO_Z * cos(gcRad);

    // 2) Nueva orientación del coche según lo giradas que estén las ruedas delanteras
    gc += glm::degrees(desp * tan(glm::radians(gr)) / batalla);
    if (gc >  180.0f) gc -= 360.0f;         // Mantener el ángulo entre -180º y 180º
    if (gc < -180.0f) gc += 360.0f;
    gcRad = glm::radians(gc);

    // 3) El eje trasero avanza "desp" unidades hacia donde mira el coche
    ex += desp * sin(gcRad);
    ez += desp * cos(gcRad);

    // 4) A partir del eje trasero se recalcula la posición del coche (su origen),
    //    haciendo el paso 1 al revés
    tx = ex - COCHE_EJE_TRASERO_Z * sin(gcRad);
    tz = ez - COCHE_EJE_TRASERO_Z * cos(gcRad);

    // 5) Las ruedas giran sobre su eje lo que corresponde a la distancia recorrida
    rr += glm::degrees(desp / COCHE_RADIO_RUEDA);
    if (rr >  360.0f) rr -= 360.0f;
    if (rr < -360.0f) rr += 360.0f;
}

/****************************************************************************************
    Gira las ruedas delanteras (como mover el volante). No mueve el coche: el coche
    solo cambia de orientación cuando además avanza o retrocede (ver Avanzar).
    El giro se limita a ±COCHE_GIRO_MAX grados, como en un coche real.
    Valores positivos = izquierda, negativos = derecha.
*****************************************************************************************/
void TPrimitiva::Girar(float incremento)
{
    gr += incremento;
    if (gr >  COCHE_GIRO_MAX) gr =  COCHE_GIRO_MAX;
    if (gr < -COCHE_GIRO_MAX) gr = -COCHE_GIRO_MAX;
}

/****************************************************************************************
    Dibuja el objeto. Lo único que hace es calcular su matriz Model y pedir a la
    escena que lo dibuje (escena.DibujarMalla), que es quien habla con los shaders.
*****************************************************************************************/
void TPrimitiva::Render(int seleccion, bool reflejo)
{
    glm::mat4   modelMatrix;

    if (tipo == COCHE_ID) {
        // Matriz del coche (posición + orientación). La usan la carrocería y las ruedas.
        glm::mat4 cocheMatrix = MatrizCoche();

        // ---- Carrocería: tal cual, con la matriz del coche
        if (escena.show_car && modelo0)
            escena.DibujarMalla(modelo0, num_vertices0, cocheMatrix, colores[0], material);

        // ---- Ruedas: el mismo modelo de rueda se dibuja 4 veces en 4 sitios distintos
        if (escena.show_wheels && modelo1) {
            // Dónde va cada rueda DENTRO del coche (medido en el modelo de Blender) y si
            // es directriz (las delanteras son las que giran con el volante)
            struct { float x, z; bool directriz; } ruedas[4] = {
                { COCHE_RUEDA_IZQ_X, COCHE_EJE_DELANTERO_Z, true  },   // Delantera izquierda
                { COCHE_RUEDA_DER_X, COCHE_EJE_DELANTERO_Z, true  },   // Delantera derecha
                { COCHE_RUEDA_IZQ_X, COCHE_EJE_TRASERO_Z,   false },   // Trasera izquierda
                { COCHE_RUEDA_DER_X, COCHE_EJE_TRASERO_Z,   false }    // Trasera derecha
            };

            for (int i = 0; i < 4; i++) {
                // Las transformaciones se van "encadenando" a partir de la del coche.
                // Leyendo el resultado de derecha a izquierda, a la rueda le pasa esto:
                //   1. (solo las del lado derecho) se voltea 180º para que la llanta
                //      mire hacia fuera del coche
                //   2. rueda sobre su eje X (rodamiento, ángulo rr)
                //   3. (solo las delanteras) gira sobre el eje Y (dirección, ángulo gr)
                //   4. se coloca en su sitio dentro del coche
                //   5. sufre lo mismo que el coche (cocheMatrix: orientación gc y posición)
                //
                // IMPORTANTE: como la rueda ya hereda el giro gc del coche (paso 5), aquí
                // NO se vuelve a aplicar gc; solo el giro extra de dirección gr. Si se
                // aplicara otra vez, las ruedas girarían el doble que el coche.
                modelMatrix = glm::translate(cocheMatrix, glm::vec3(ruedas[i].x, COCHE_RUEDA_Y, ruedas[i].z));
                if (ruedas[i].directriz)
                    modelMatrix = glm::rotate(modelMatrix, glm::radians(gr), glm::vec3(0, 1, 0));   // dirección
                modelMatrix = glm::rotate(modelMatrix, glm::radians(rr), glm::vec3(1, 0, 0));       // rodamiento
                if (ruedas[i].x < 0)
                    modelMatrix = glm::rotate(modelMatrix, glm::radians(180.0f), glm::vec3(0, 0, 1));

                escena.DibujarMalla(modelo1, num_vertices1, modelMatrix, colores[1], material1);
            }
        }
        return;
    }

    // ---- Resto de objetos (estáticos): Model = Trasladar * Rotar(ry en Y) * Escalar
    // (se escala primero, luego se gira y por último se lleva a su sitio)
    if (escena.show_road && modelo0) {
        modelMatrix = glm::mat4(1.0f);
        modelMatrix = glm::translate(modelMatrix, glm::vec3(tx, ty, tz));
        modelMatrix = glm::rotate(modelMatrix, glm::radians(ry), glm::vec3(0, 1, 0));
        modelMatrix = glm::scale(modelMatrix, glm::vec3(sx, sy, sz));

        escena.DibujarMalla(modelo0, num_vertices0, modelMatrix, colores[0], material);
    }
}

//************************************************************** Clase TEscena

// Constructor: deja todas las opciones en su valor inicial
TEscena::TEscena() {

    seleccion = 1;          // Al arrancar está seleccionado el coche 1
    num_objects = 0;
    num_cars = 0;

    show_car = 1;
    show_wheels = 1;
    show_road = 1;
    show_ejes = 1;
    show_focos = 1;

    // live variables usadas por GLUI en TGui (la interfaz las modifica directamente)
    modo_visual = MODO_SOLIDO;
    z_buffer    = 1;                    // z-buffer activado
    culling     = 0;                    // culling desactivado
    sentido     = 0;                    // caras frontales en sentido antihorario (CCW), lo normal en OpenGL
    sombreado   = SOMBREADO_PHONG;
    camara      = CAMARA_LIBRE;
    proyeccion  = PROY_PERSP_1PF;
    obl_alfa    = 30.0f;                // Valores iniciales de la oblicua general
    obl_L       = 0.75f;

    scale = 100.0;                      // 100 = tamaño real (zoom del 100%)
    xy_aspect = 1;
    last_x = 0;
    last_y = 0;
    dist_objetivo = 45.0f;
    att_scale = 1.0f;

    memcpy(view_position, view_position_c, 3*sizeof(float));
    memcpy(view_rotate, view_rotate_c, 16*sizeof(float));

    luz_ambiente = 0.3f;                // 30% de luz ambiental
    for (int i = 0; i < NUM_LUCES; i++) {
        luz_on[i] = 1;
        luz_intensidad[i] = luz_intensidad_c[i];
        memcpy(luz_posicion[i], luz_posicion_c[i], 3*sizeof(float));
    }

    for (int i = 0; i < NUM_SOMBREADOS; i++) shaderPrograms[i] = NULL;
    shaderProgram = NULL;

    geo_anillo = geo_flecha = geo_esfera = geo_ejes = geo_cubo = NULL;
    num_anillo = num_flecha = num_esfera = num_ejes = num_cubo = 0;
}

/****************************************************************************************
    Inicialización de OpenGL: se ejecuta UNA vez al arrancar.
      1. Inicia GLEW (da acceso a las funciones modernas de OpenGL).
      2. Compila los 3 programas de shaders (plano, Gouraud y Phong).
      3. Configura el z-buffer y el stencil buffer.
      4. Crea la geometría auxiliar (anillo, flecha, esferas de los focos, ejes).
*****************************************************************************************/
void TEscena::InitGL()
{
    int tx, ty, tw, th;

    // Inicialización de GLEW
    std::cout << "Inicializando GLEW" << std::endl << std::endl;
    if(glewInit() != GLEW_OK)
        throw std::runtime_error("glewInit failed");

    // Información de la tarjeta gráfica (útil si algo falla)
    std::cout << "OpenGL version: " << glGetString(GL_VERSION) << std::endl;
    std::cout << "GLSL version: " << glGetString(GL_SHADING_LANGUAGE_VERSION) << std::endl;
    std::cout << "Vendedor: " << glGetString(GL_VENDOR) << std::endl;
    std::cout << "Renderer: " << glGetString(GL_RENDERER) << std::endl;

    // ---- Shaders
    // Como recomienda la presentación, hay un programa (vertex + fragment shader)
    // SEPARADO para cada tipo de sombreado. En cada fotograma se activa el que esté
    // elegido en la interfaz (ver UsarPrograma).
    std::cout << std::endl << "Cargando Shaders" << std::endl;

    const char *vs[NUM_SOMBREADOS] = { "../../Shaders/FlatVS.glsl", "../../Shaders/GouraudVS.glsl", "../../Shaders/PhongVS.glsl" };
    const char *fs[NUM_SOMBREADOS] = { "../../Shaders/FlatFS.glsl", "../../Shaders/GouraudFS.glsl", "../../Shaders/PhongFS.glsl" };

    try {
        for (int i = 0; i < NUM_SOMBREADOS; i++) {
            Shader shader;
            std::vector<GLuint> shaders;
            shaders.push_back(shader.LoadShader(vs[i], GL_VERTEX_SHADER));
            shaders.push_back(shader.LoadShader(fs[i], GL_FRAGMENT_SHADER));
            shaderPrograms[i] = new Program(shaders);       // Compila y enlaza
        }
    } catch (std::exception &e) {
        // Si un shader tiene un error, se muestra el mensaje del compilador y se sale
        std::cerr << std::endl << "ERROR cargando shaders: " << e.what() << std::endl;
        exit(1);
    }

    UsarPrograma(sombreado);

    // ---- z-buffer (prueba de profundidad)
    // GL_LESS: un fragmento solo se dibuja si está MÁS CERCA que lo ya dibujado en
    // ese píxel. Se activa/desactiva en cada fotograma según la interfaz.
    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LESS);

    // ---- Stencil buffer (para seleccionar coches con el ratón)
    // El stencil es una "capa invisible" que guarda un número entero por píxel.
    // Cada coche escribe en ella su identificador (1, 2...) y el resto de la escena
    // escribe 0. Al hacer clic se lee el número del píxel y se sabe qué coche es.
    GLint stencilBits = 0;
    glGetIntegerv(GL_STENCIL_BITS, &stencilBits);
    std::cout << "Bits de stencil: " << stencilBits << std::endl;   // 8 bits -> valores 0..255

    glEnable(GL_STENCIL_TEST);
    glStencilMask(0xFF);                        // Se pueden escribir los 8 bits
    glClearStencil(0);                          // Al borrar la pantalla, el stencil queda a 0 ("nada")
    // glStencilOp(si falla stencil, si falla profundidad, si pasan los dos):
    // solo se escribe el identificador cuando el fragmento es VISIBLE (pasa el
    // z-buffer). Así, si un coche está tapado por una casa, no se puede seleccionar
    // a través de ella.
    glStencilOp(GL_KEEP, GL_KEEP, GL_REPLACE);

    glPointSize(3.0f);                          // Tamaño de los puntos en el modo "Puntos"

    // Relación de aspecto inicial (ancho / alto) de la zona de dibujo
    GLUI_Master.get_viewport_area( &tx, &ty, &tw, &th );
    if (th <= 0) th = 1;
    xy_aspect = (float)tw / (float)th;

    CrearGeometriaAuxiliar();
}

/****************************************************************************************
    Activa el programa de shaders del sombreado elegido (plano / Gouraud / Phong).

    Cada programa es independiente, así que hay que volver a preguntarle a OpenGL
    dónde está cada variable (sus "locations" o "handlers") para poder enviarle datos.
*****************************************************************************************/
void TEscena::UsarPrograma(int tipo)
{
    shaderProgram = shaderPrograms[tipo];
    GLuint id = shaderProgram->ReturnProgramID();

    glUseProgram(id);

    // Si un programa no usa alguna variable, glGetUniformLocation devuelve -1.
    // No pasa nada: OpenGL ignora sin quejarse cualquier envío a la location -1.
    aPositionLocation         = glGetAttribLocation(id, A_POSITION);
    aNormalLocation           = glGetAttribLocation(id, A_NORMAL);
    uProjectionMatrixLocation = glGetUniformLocation(id, U_PROJECTIONMATRIX);
    uMVMatrixLocation         = glGetUniformLocation(id, U_MVMATRIX);
    uColorLocation            = glGetUniformLocation(id, U_COLOR);
    uUnlitLocation            = glGetUniformLocation(id, U_UNLIT);
    uMatAmbientLocation       = glGetUniformLocation(id, U_MAT_AMBIENT);
    uMatDiffuseLocation       = glGetUniformLocation(id, U_MAT_DIFFUSE);
    uMatSpecularLocation      = glGetUniformLocation(id, U_MAT_SPECULAR);
    uShininessLocation        = glGetUniformLocation(id, U_SHININESS);
    uLightPosLocation         = glGetUniformLocation(id, U_LIGHTPOS);
    uLightIntensityLocation   = glGetUniformLocation(id, U_LIGHTINTENSITY);
    uAmbientLocation          = glGetUniformLocation(id, U_AMBIENT);
    uAttScaleLocation         = glGetUniformLocation(id, U_ATTSCALE);

    // Habilitamos el paso de attributes (posición y normal de cada vértice)
    if (aPositionLocation >= 0) glEnableVertexAttribArray(aPositionLocation);
    if (aNormalLocation   >= 0) glEnableVertexAttribArray(aNormalLocation);
}

/****************************************************************************************
    Orientación de la cámara libre para cada una de las 12 vistas del selector.

    Para cada vista se elige DESDE DÓNDE se mira el origen del mundo (vector "c").
    Por ejemplo, c = (0, 1, 0) significa "desde arriba". Todas las vistas se
    definen respecto a los EJES GLOBALES (los del mundo), no respecto a un coche.

    IMPORTANTE: esto solo cambia la matriz View (la cámara). Los objetos NO se giran
    ni se mueven para conseguir una vista.

    Se devuelve solo la parte de ROTACIÓN de glm::lookAt; la distancia de la cámara
    la pone view_position (ver CalcularVista).
*****************************************************************************************/
glm::mat4 TEscena::VistaPredefinida()
{
    glm::vec3 c(0.0f, 0.0f, 1.0f);      // Dirección desde el origen hacia la cámara
    glm::vec3 up(0.0f, 1.0f, 0.0f);     // Qué dirección se ve "hacia arriba" en pantalla

    const float theta = glm::radians(35.0f);    // giro horizontal (alrededor de Y)
    const float phi   = glm::radians(30.0f);    // elevación (cuánto se levanta la cámara)

    switch (proyeccion) {
        case PROY_PERSP_1PF:            // Frontal desde +Z: los ejes X e Y quedan paralelos
        case PROY_ALZADO:               // a la pantalla y solo las líneas en Z se juntan en
        case PROY_CABALLERA:            // un punto de fuga. Las oblicuas también parten de
        case PROY_CABINET:              // esta vista frontal (su efecto se añade en la
        case PROY_OBLICUA:              // proyección, ver CalcularProyeccion).
            c = glm::vec3(0.0f, 0.0f, 1.0f);
            break;
        case PROY_PERSP_2PF:            // Cámara girada theta alrededor de Y: X y Z tienen
                                        // fuga (2 puntos), Y sigue vertical
            c = glm::vec3(sin(theta), 0.0f, cos(theta));
            break;
        case PROY_PERSP_3PF:            // Girada y además elevada: ningún eje queda paralelo
                                        // a la pantalla (3 puntos de fuga)
            c = glm::vec3(sin(theta)*cos(phi), sin(phi), cos(theta)*cos(phi));
            break;
        case PROY_PLANTA:               // Desde arriba (+Y). Aquí "up" NO puede ser (0,1,0)
                                        // porque sería paralelo a la dirección de mirada y
                                        // la cámara no sabría cómo orientarse: se usa -Z.
            c  = glm::vec3(0.0f, 1.0f, 0.0f);
            up = glm::vec3(0.0f, 0.0f, -1.0f);
            break;
        case PROY_PERFIL:               // Desde un lado (+X)
            c = glm::vec3(1.0f, 0.0f, 0.0f);
            break;
        case PROY_ISOMETRICA:           // Igual de inclinada respecto a los 3 ejes: los 3 se
                                        // ven acortados en la misma proporción
            c = glm::vec3(1.0f, 1.0f, 1.0f);
            break;
        case PROY_DIMETRICA:            // Dos componentes iguales (X y Z): esos dos ejes se
                                        // acortan igual y el tercero (Y) distinto
            c = glm::vec3(1.0f, 0.5f, 1.0f);
            break;
        case PROY_TRIMETRICA:           // Tres componentes distintas: cada eje se acorta en
                                        // una proporción diferente
            c = glm::vec3(1.0f, 0.75f, 0.45f);
            break;
    }

    glm::mat4 V = glm::lookAt(glm::normalize(c), glm::vec3(0.0f), up);
    return glm::mat4(glm::mat3(V));     // Nos quedamos solo con la rotación
}

// Coche al que siguen las cámaras de seguimiento y aérea: el seleccionado o, si no
// hay ninguno seleccionado, el primer coche.
TPrimitiva *TEscena::CocheCamara()
{
    TPrimitiva *car = GetCar(seleccion);
    if (!car && num_cars > 0) car = cars[0];
    return car;
}

/****************************************************************************************
    Calcula la matriz View (la cámara) según la cámara elegida en la interfaz.

    glm::lookAt(eye, center, up) construye una cámara situada en "eye", que mira hacia
    el punto "center" y cuya dirección "arriba" es "up".

    Además calcula:
      - dist_objetivo: distancia de la cámara al punto que mira. La usan las
        proyecciones paralelas para saber qué tamaño de escena enseñar.
      - att_scale: corrección para que el zoom no cambie la atenuación de las luces.
*****************************************************************************************/
void TEscena::CalcularVista()
{
    TPrimitiva *car = CocheCamara();
    int cam = camara;
    if (!car) cam = CAMARA_LIBRE;       // Sin coches, solo tiene sentido la cámara libre

    switch (cam) {
        case CAMARA_LIBRE: {
            // Se combinan, de derecha a izquierda:
            //   S(zoom)              : escala del zoom (scale / 100)
            //   VistaPredefinida()   : orientación de la vista elegida (planta, isométrica...)
            //   rotateMatrix         : rotación extra hecha con el ratón o la bola de GLUI
            //   translate            : desplazamiento hecho con el ratón o los controles de GLUI
            // Así el usuario puede modificar la vista predefinida sin tocar la geometría.
            glm::mat4 rotateMatrix = glm::make_mat4(view_rotate);
            viewMatrix = glm::mat4(1.0f);
            viewMatrix = glm::translate(viewMatrix, glm::vec3(view_position[0], view_position[1], view_position[2]));
            viewMatrix = viewMatrix * rotateMatrix * VistaPredefinida();
            viewMatrix = glm::scale(viewMatrix, glm::vec3(scale/100.0, scale/100.0, scale/100.0));

            dist_objetivo = -view_position[2];
            if (dist_objetivo < 1.0f) dist_objetivo = 1.0f;
            att_scale = (scale > 0.01f) ? 100.0f / scale : 1.0f;
            break;
        }
        case CAMARA_SEGUIMIENTO: {
            // Cámara detrás del coche y algo elevada, mirando hacia él.
            //   f   = dirección hacia la que mira el coche = (sin gc, 0, cos gc)
            //   eye = posición del coche - d * f  (d unidades por detrás)
            //         + (0, h, 0)                 (h unidades más alta)
            // Como f depende de gc, la cámara gira con el coche y siempre queda detrás.
            const float d = 8.0f, h = 3.0f, hObjetivo = 1.0f;
            float gcRad = glm::radians(car->gc);
            glm::vec3 P(car->tx, car->ty, car->tz);
            glm::vec3 f(sin(gcRad), 0.0f, cos(gcRad));
            glm::vec3 eye    = P - d * f + glm::vec3(0.0f, h, 0.0f);
            glm::vec3 center = P + glm::vec3(0.0f, hObjetivo, 0.0f);   // Mira un poco por encima del coche

            viewMatrix    = glm::lookAt(eye, center, glm::vec3(0.0f, 1.0f, 0.0f));
            dist_objetivo = glm::length(center - eye);
            att_scale     = 1.0f;
            break;
        }
        case CAMARA_AEREA: {
            // Cámara justo encima del coche (h unidades más alta) mirando hacia abajo.
            // Como mira en vertical, el vector "up" NO puede ser (0,1,0) (sería
            // paralelo a la dirección de mirada). Se usa la dirección del coche, f,
            // así el coche aparece siempre apuntando hacia la parte de arriba de la pantalla.
            const float h = 25.0f;
            float gcRad = glm::radians(car->gc);
            glm::vec3 P(car->tx, car->ty, car->tz);
            glm::vec3 f(sin(gcRad), 0.0f, cos(gcRad));

            viewMatrix    = glm::lookAt(P + glm::vec3(0.0f, h, 0.0f), P, f);
            dist_objetivo = h;
            att_scale     = 1.0f;
            break;
        }
    }
}

/****************************************************************************************
    Calcula la matriz Projection según la vista elegida.

      - Perspectivas (1, 2 y 3 puntos de fuga): glm::perspective. Los objetos lejanos
        se ven más pequeños. Las tres usan LA MISMA proyección; lo que cambia entre
        ellas es la orientación de la cámara (View).
      - Planta, alzado, perfil, isométrica, dimétrica y trimétrica: glm::ortho
        (proyección paralela). Los objetos NO se hacen más pequeños con la distancia.
        Entre ellas también solo cambia la orientación de la cámara.
      - Caballera, Cabinet y oblicua general: ortográfica + un "cizallamiento" (H) que
        desplaza en diagonal los puntos según su profundidad. Así la cara frontal se
        ve sin deformar y la profundidad se dibuja inclinada.
*****************************************************************************************/
void TEscena::CalcularProyeccion()
{
    if (proyeccion <= PROY_PERSP_3PF) {
        // Campo de visión vertical de 45º; planos de recorte a 0.1 y 1000 unidades
        projectionMatrix = glm::perspective(glm::radians(45.0f), xy_aspect, 0.1f, 1000.0f);
        return;
    }

    // Caja de visión ortográfica. Se le da el mismo tamaño que vería la perspectiva a
    // la distancia del punto observado, para que al cambiar de una a otra la escena
    // no cambie bruscamente de tamaño. (tan(22.5º) porque 22.5º es la mitad de 45º)
    float h = dist_objetivo * tan(glm::radians(22.5f));     // mitad de la altura visible
    float w = h * xy_aspect;                                 // mitad de la anchura visible
    glm::mat4 Po = glm::ortho(-w, w, -h, h, -1000.0f, 1000.0f);

    // Parámetros del cizallamiento de las oblicuas:
    //   L    = cuánto se reduce la profundidad (1 = tamaño real, 0.5 = a la mitad)
    //   alfa = ángulo con el que se dibuja el eje de profundidad en la pantalla
    float L = 0.0f, alfa = 0.0f;
    switch (proyeccion) {
        case PROY_CABALLERA: L = 1.0f;  alfa = 45.0f;    break;   // profundidad a tamaño real
        case PROY_CABINET:   L = 0.5f;  alfa = 45.0f;    break;   // profundidad a la mitad
        case PROY_OBLICUA:   L = obl_L; alfa = obl_alfa; break;   // valores elegidos en la interfaz
        default:
            projectionMatrix = Po;      // Planta, alzado, perfil y axonométricas: solo ortográfica
            return;
    }

    // Matriz de cizallamiento H. Cada punto se desplaza en la pantalla según su
    // profundidad z (en coordenadas de cámara):
    //     x' = x - L * cos(alfa) * z
    //     y' = y - L * sin(alfa) * z
    // El signo es negativo porque en OpenGL lo que está delante de la cámara tiene z
    // negativa; así, cuanto más lejos está un punto, más se desplaza hacia el ángulo alfa.
    float a = glm::radians(alfa);
    glm::mat4 H(1.0f);
    H[2][0] = -L * cos(a);      // Ojo: GLM indexa las matrices como m[columna][fila]
    H[2][1] = -L * sin(a);

    // Si se aplicara H tal cual, como la escena está lejos de la cámara (z grande),
    // TODA la escena se desplazaría fuera de la pantalla. Para evitarlo se mide la
    // profundidad respecto al punto observado (zc) en vez de respecto a la cámara:
    //     Hc = Trasladar(zc) * H * Trasladar(-zc)
    // Esto solo afecta a la proyección; los objetos siguen sin modificarse.
    float zc = -dist_objetivo;
    glm::mat4 Hc = glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, 0.0f, zc)) * H *
                   glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, 0.0f, -zc));

    projectionMatrix = Po * Hc;     // Primero se cizalla y después se proyecta en paralelo
}

// Devuelve la cámara libre a su posición inicial (sin rotación extra ni zoom) y
// actualiza los controles de GLUI para que muestren lo mismo
void TEscena::ResetVista()
{
    memcpy(view_position, view_position_c, 3*sizeof(float));
    memcpy(view_rotate, view_rotate_c, 16*sizeof(float));
    scale = 100.0;
    if (gui.view_rot) gui.view_rot->reset();
    memcpy(view_rotate, view_rotate_c, 16*sizeof(float));
    GLUI_Master.sync_live_all();
}

/************************** TEscena::AddCar(TPrimitiva *car) *****************/

void TEscena::AddCar(TPrimitiva *car)
{
    cars[num_cars] = car;
    num_cars++;
}

/******************** TEscena::AddObject(TPrimitiva *object) *****************/

void TEscena::AddObject(TPrimitiva *object)
{
    objects[num_objects] = object;
    num_objects++;
}

/******************** TPrimitiva *TEscena::GetCar(int id) ********************/

// Busca el coche con ese identificador. Devuelve NULL si no existe (por ejemplo,
// id = 0 significa "ningún coche seleccionado").
TPrimitiva *TEscena::GetCar(int id)
{
    TPrimitiva *p=NULL;

    for (int i=0; i<num_cars; i++)
    {
        if (cars[i]->ID==id)
        {
            p = cars[i];
        }

    }
    return(p);
}

/******************** TEscena::RenderCars() **********************************/

void TEscena::RenderCars(bool reflejo) {

    for (int i=0; i<num_cars; i++)
    {
        // Antes de dibujar cada coche se le dice al stencil qué número escribir:
        // GL_ALWAYS = escribirlo siempre (si el píxel es visible), con el valor ID.
        // Así cada píxel del coche 1 guarda un 1, cada píxel del coche 2 un 2, etc.
        glStencilFunc(GL_ALWAYS, cars[i]->ID, 0xFF);
        cars[i]->Render(seleccion, reflejo);
    }
    glStencilFunc(GL_ALWAYS, 0, 0xFF);      // Lo que se dibuje después vuelve a escribir 0
}

/******************** TEscena::RenderObjects() *******************************/

void TEscena::RenderObjects(bool reflejo) {

    // Edificios, calle, farolas... no se pueden seleccionar: escriben 0 en el stencil
    glStencilFunc(GL_ALWAYS, 0, 0xFF);
    for (int i=0; i<num_objects; i++)
    {
        objects[i]->Render(seleccion, reflejo);
    }
}

/****************************************************************************************
    Envía al shader las propiedades del material (ka, kd, ks y n).

    Si el material es "de color" (Mate o Pintura), ka y kd se multiplican por el
    color del objeto; por eso cambiar el color de la carrocería en la interfaz
    cambia el color con el que se ve el coche.
*****************************************************************************************/
void TEscena::AplicarMaterial(int material, const float *color)
{
    if (material < 0 || material >= NUM_MATERIALES) material = MAT_MATE;
    TMaterial &m = materiales[material];

    float ka[3], kd[3];
    for (int k = 0; k < 3; k++) {
        ka[k] = m.ambient[k] * (m.usaColor ? color[k] : 1.0f);
        kd[k] = m.diffuse[k] * (m.usaColor ? color[k] : 1.0f);
    }
    glUniform3fv(uMatAmbientLocation,  1, ka);
    glUniform3fv(uMatDiffuseLocation,  1, kd);
    glUniform3fv(uMatSpecularLocation, 1, m.specular);
    glUniform1f (uShininessLocation,   m.shininess);
    glUniform4fv(uColorLocation,       1, color);
}

/****************************************************************************************
    Dibuja un modelo. Es la función que de verdad "habla" con los shaders:
      1. Calcula ModelView = View * Model y la envía al vertex shader.
      2. Envía el material.
      3. Indica dónde están en memoria las posiciones y las normales de los vértices.
      4. Manda dibujar (glDrawArrays).
*****************************************************************************************/
void TEscena::DibujarMalla(float *datos, int num_vertices, const glm::mat4 &model,
                           const float *color, int material, GLenum modo)
{
    // ModelView = View * Model
    glm::mat4 modelViewMatrix = viewMatrix * model;
    glUniformMatrix4fv(uMVMatrixLocation, 1, GL_FALSE, &modelViewMatrix[0][0]);

    AplicarMaterial(material, color);

    // Cada vértice ocupa 8 floats (STRIDE = 32 bytes): x y z | A B C | u v
    //   - la posición empieza en el float 0 del vértice  -> datos
    //   - la normal empieza en el float 3 del vértice    -> datos + 3
    glVertexAttribPointer(aPositionLocation, POSITION_COMPONENT_COUNT, GL_FLOAT, GL_FALSE, STRIDE, datos);
    glVertexAttribPointer(aNormalLocation, NORMAL_COMPONENT_COUNT, GL_FLOAT, GL_FALSE, STRIDE, datos+3);

    glDrawArrays(modo, 0, num_vertices);
}

// Igual que DibujarMalla pero sin iluminación (u_Unlit = 1): el objeto se pinta de
// un color plano. Se usa para los elementos de ayuda (marcador, focos, ejes), que
// deben verse siempre igual de claros.
void TEscena::DibujarAuxiliar(float *datos, int num_vertices, const glm::mat4 &model,
                              const float *color, GLenum modo)
{
    glUniform1i(uUnlitLocation, 1);
    DibujarMalla(datos, num_vertices, model, color, MAT_MATE, modo);
    glUniform1i(uUnlitLocation, 0);
}

/****************************************************************************************
    Marcador del coche seleccionado:
      - un anillo amarillo en el suelo, alrededor del coche (gira y se mueve con él);
      - una flecha naranja flotando encima, que sube, baja y gira (animada con el tiempo).
*****************************************************************************************/
void TEscena::DibujarMarcadorSeleccion()
{
    TPrimitiva *car = GetCar(seleccion);
    if (!car) return;                   // Ningún coche seleccionado: no hay marcador

    static const float colorAnillo[4] = { 1.0f, 0.85f, 0.0f, 1.0f };
    static const float colorFlecha[4] = { 1.0f, 0.35f, 0.1f, 1.0f };

    glm::mat4 cocheMatrix = car->MatrizCoche();

    // Anillo: parte de la matriz del coche (así le sigue), se baja hasta el suelo
    // (altura de la base de las ruedas + un poco para que no quede bajo el asfalto),
    // se centra en el coche (z = 0.17) y se estira hasta formar una elipse que lo rodea.
    glm::mat4 m = glm::translate(cocheMatrix, glm::vec3(0.0f, COCHE_RUEDA_Y - COCHE_RADIO_RUEDA + 0.06f, 0.17f));
    m = glm::scale(m, glm::vec3(1.6f, 1.0f, 2.9f));
    DibujarAuxiliar(geo_anillo, num_anillo, m, colorAnillo);

    // Flecha: encima del coche, con una pequeña oscilación (seno del tiempo) y girando
    float t = glutGet(GLUT_ELAPSED_TIME) / 1000.0f;        // segundos desde que arrancó el programa
    m = glm::translate(glm::mat4(1.0f), glm::vec3(car->tx, car->ty + 2.4f + 0.25f*sin(3.0f*t), car->tz));
    m = glm::rotate(m, 1.5f*t, glm::vec3(0, 1, 0));
    DibujarAuxiliar(geo_flecha, num_flecha, m, colorFlecha);
}

// Dibuja una pequeña esfera donde está cada foco de luz (amarilla si está
// encendido, gris si está apagado) para ver hacia dónde se mueven
void TEscena::DibujarFocos()
{
    if (!show_focos) return;

    static const float colorOn[4]  = { 1.0f, 1.0f, 0.3f, 1.0f };
    static const float colorOff[4] = { 0.3f, 0.3f, 0.3f, 1.0f };

    for (int i = 0; i < NUM_LUCES; i++) {
        glm::mat4 m = glm::translate(glm::mat4(1.0f), glm::vec3(luz_posicion[i][0], luz_posicion[i][1], luz_posicion[i][2]));
        m = glm::scale(m, glm::vec3(0.8f));
        DibujarAuxiliar(geo_esfera, num_esfera, m, luz_on[i] ? colorOn : colorOff);
    }
}

/****************************************************************************************
    Referencia de los ejes globales en el origen del mundo:
      X en rojo, Y en verde, Z en azul, más un cubo blanco alineado con ellos.
    Sirven para comprobar el efecto de cada proyección (puntos de fuga, ángulos de
    las axonométricas, inclinación de la profundidad en las oblicuas...).
*****************************************************************************************/
void TEscena::DibujarEjes()
{
    if (!show_ejes) return;

    static const float colX[4]    = { 1.0f, 0.1f, 0.1f, 1.0f };
    static const float colY[4]    = { 0.1f, 1.0f, 0.1f, 1.0f };
    static const float colZ[4]    = { 0.2f, 0.3f, 1.0f, 1.0f };
    static const float colCubo[4] = { 1.0f, 1.0f, 1.0f, 1.0f };

    glm::mat4 I(1.0f);      // Están en el origen: su matriz Model es la identidad

    // Se desactiva el z-buffer para que se dibujen por encima de todo (si no,
    // quedarían ocultos bajo el asfalto)
    glDisable(GL_DEPTH_TEST);
    glLineWidth(3.0f);
    DibujarAuxiliar(geo_ejes,      2, I, colX, GL_LINES);   // vértices 0-1: eje X
    DibujarAuxiliar(geo_ejes + 16, 2, I, colY, GL_LINES);   // vértices 2-3: eje Y (16 floats = 2 vértices)
    DibujarAuxiliar(geo_ejes + 32, 2, I, colZ, GL_LINES);   // vértices 4-5: eje Z
    glLineWidth(1.5f);
    DibujarAuxiliar(geo_cubo, num_cubo, I, colCubo, GL_LINES);
    glLineWidth(1.0f);
    if (z_buffer) glEnable(GL_DEPTH_TEST);                   // Se deja como estaba
}

/****************************************************************************************
    Geometría auxiliar creada por código (no viene de Blender).
    Se guarda con el mismo formato que los .3ds (8 floats por vértice) para poder
    dibujarla con la misma función DibujarMalla.
*****************************************************************************************/

// Añade un vértice (posición + normal; las coordenadas de textura se dejan a 0)
static void PushV(std::vector<float> &v, float x, float y, float z, float nx, float ny, float nz)
{
    v.push_back(x);  v.push_back(y);  v.push_back(z);
    v.push_back(nx); v.push_back(ny); v.push_back(nz);
    v.push_back(0);  v.push_back(0);
}

// Copia los vértices a un array normal de floats (lo que espera DibujarMalla)
static float *CopiarGeometria(const std::vector<float> &v, int *num_vertices)
{
    *num_vertices = (int)v.size() / 8;
    float *datos = new float[v.size()];
    memcpy(datos, &v[0], v.size() * sizeof(float));
    return datos;
}

void TEscena::CrearGeometriaAuxiliar()
{
    const float PI = 3.14159265f;
    std::vector<float> v;

    // ---- Anillo: una corona circular plana (en el suelo, plano XZ) de radio 1.
    // Se divide en N "trozos de pizza"; cada trozo de corona son 2 triángulos.
    const int N = 64;
    const float rIn = 0.85f, rOut = 1.0f;       // radio interior y exterior
    for (int i = 0; i < N; i++) {
        float a0 = 2*PI*i/N, a1 = 2*PI*(i+1)/N;
        float c0 = cos(a0), s0 = sin(a0), c1 = cos(a1), s1 = sin(a1);
        PushV(v, rIn*c0, 0, rIn*s0, 0,1,0);  PushV(v, rIn*c1, 0, rIn*s1, 0,1,0);  PushV(v, rOut*c0, 0, rOut*s0, 0,1,0);
        PushV(v, rOut*c0, 0, rOut*s0, 0,1,0); PushV(v, rIn*c1, 0, rIn*s1, 0,1,0); PushV(v, rOut*c1, 0, rOut*s1, 0,1,0);
    }
    geo_anillo = CopiarGeometria(v, &num_anillo);

    // ---- Flecha apuntando hacia abajo: un cono (con la punta en el origen) y encima
    // un cilindro fino (el "palo" de la flecha)
    v.clear();
    const int M = 24;
    const float rCono = 0.35f, hCono = 0.6f, rVastago = 0.12f, hVastago = 1.3f;
    for (int i = 0; i < M; i++) {
        float a0 = 2*PI*i/M, a1 = 2*PI*(i+1)/M;
        float c0 = cos(a0), s0 = sin(a0), c1 = cos(a1), s1 = sin(a1);
        // Lateral del cono y su base
        PushV(v, 0, 0, 0, 0,-1,0);
        PushV(v, rCono*c0, hCono, rCono*s0, c0,0,s0);
        PushV(v, rCono*c1, hCono, rCono*s1, c1,0,s1);
        PushV(v, 0, hCono, 0, 0,1,0);
        PushV(v, rCono*c1, hCono, rCono*s1, 0,1,0);
        PushV(v, rCono*c0, hCono, rCono*s0, 0,1,0);
        // Lateral del cilindro (2 triángulos) y su tapa superior
        PushV(v, rVastago*c0, hCono, rVastago*s0, c0,0,s0);
        PushV(v, rVastago*c1, hCono, rVastago*s1, c1,0,s1);
        PushV(v, rVastago*c0, hVastago, rVastago*s0, c0,0,s0);
        PushV(v, rVastago*c0, hVastago, rVastago*s0, c0,0,s0);
        PushV(v, rVastago*c1, hCono, rVastago*s1, c1,0,s1);
        PushV(v, rVastago*c1, hVastago, rVastago*s1, c1,0,s1);
        PushV(v, 0, hVastago, 0, 0,1,0);
        PushV(v, rVastago*c0, hVastago, rVastago*s0, 0,1,0);
        PushV(v, rVastago*c1, hVastago, rVastago*s1, 0,1,0);
    }
    geo_flecha = CopiarGeometria(v, &num_flecha);

    // ---- Esfera de radio 1 (para marcar los focos). Se construye como un globo
    // terráqueo: ST franjas de latitud y SL gajos de longitud; cada casilla son 2
    // triángulos. En una esfera centrada en el origen la normal es el propio punto.
    v.clear();
    const int ST = 10, SL = 16;
    for (int i = 0; i < ST; i++) {
        float p0 = PI*i/ST - PI/2, p1 = PI*(i+1)/ST - PI/2;     // latitudes
        for (int j = 0; j < SL; j++) {
            float t0 = 2*PI*j/SL, t1 = 2*PI*(j+1)/SL;            // longitudes
            float x00 = cos(p0)*cos(t0), y00 = sin(p0), z00 = cos(p0)*sin(t0);
            float x01 = cos(p0)*cos(t1), y01 = sin(p0), z01 = cos(p0)*sin(t1);
            float x10 = cos(p1)*cos(t0), y10 = sin(p1), z10 = cos(p1)*sin(t0);
            float x11 = cos(p1)*cos(t1), y11 = sin(p1), z11 = cos(p1)*sin(t1);
            PushV(v, x00,y00,z00, x00,y00,z00); PushV(v, x10,y10,z10, x10,y10,z10); PushV(v, x01,y01,z01, x01,y01,z01);
            PushV(v, x01,y01,z01, x01,y01,z01); PushV(v, x10,y10,z10, x10,y10,z10); PushV(v, x11,y11,z11, x11,y11,z11);
        }
    }
    geo_esfera = CopiarGeometria(v, &num_esfera);

    // ---- Ejes globales: 3 segmentos de longitud LEJE que salen del origen
    v.clear();
    const float LEJE = 12.0f;
    PushV(v, 0,0,0, 0,1,0); PushV(v, LEJE,0,0, 0,1,0);     // X
    PushV(v, 0,0,0, 0,1,0); PushV(v, 0,LEJE,0, 0,1,0);     // Y
    PushV(v, 0,0,0, 0,1,0); PushV(v, 0,0,LEJE, 0,1,0);     // Z
    geo_ejes = CopiarGeometria(v, &num_ejes);

    // ---- Cubo de referencia (solo aristas) alineado con los ejes: [-2,2] x [0,4] x [-2,2]
    v.clear();
    float x0 = -2, x1 = 2, y0 = 0, y1 = 4, z0 = -2, z1 = 2;
    float esq[8][3] = { {x0,y0,z0},{x1,y0,z0},{x1,y0,z1},{x0,y0,z1},      // 4 esquinas de abajo
                        {x0,y1,z0},{x1,y1,z0},{x1,y1,z1},{x0,y1,z1} };    // 4 esquinas de arriba
    int aristas[12][2] = { {0,1},{1,2},{2,3},{3,0},          // cuadrado de abajo
                           {4,5},{5,6},{6,7},{7,4},          // cuadrado de arriba
                           {0,4},{1,5},{2,6},{3,7} };        // aristas verticales
    for (int i = 0; i < 12; i++)
        for (int k = 0; k < 2; k++)
            PushV(v, esq[aristas[i][k]][0], esq[aristas[i][k]][1], esq[aristas[i][k]][2], 0,1,0);
    geo_cubo = CopiarGeometria(v, &num_cubo);
}

/***************************************** TEscena::DrawScene() **************
    Dibuja la escena completa, pero SIN mostrarla todavía en pantalla (se dibuja en
    el "back buffer", una imagen oculta). Se usa en dos sitios:
      - Render(): dibuja y después muestra la imagen (glutSwapBuffers).
      - Pick3D(): dibuja para rellenar el stencil y leer qué hay bajo el ratón.
*****************************************************************************/

void TEscena::DrawScene()
{
    // Borrar la imagen anterior: color de fondo (cielo), profundidad y stencil.
    // glClear respeta la máscara de escritura del stencil, así que se asegura que
    // esté abierta (0xFF) para que el stencil se ponga a 0 de verdad.
    glClearColor(0.0, 0.7, 0.9, 1.0);
    glStencilMask(0xFF);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT | GL_STENCIL_BUFFER_BIT);

    // ---- Características que se activan/desactivan desde la interfaz

    // Z-buffer: si está desactivado, lo que se dibuja después tapa a lo anterior
    // aunque esté más lejos (depende del orden de dibujo, no de la distancia)
    if (z_buffer) glEnable(GL_DEPTH_TEST);
    else          glDisable(GL_DEPTH_TEST);

    // Culling: no se dibujan los triángulos que están "de espaldas" a la cámara
    // (las caras traseras). Ahorra trabajo, pero NO sustituye al z-buffer.
    if (culling) {
        glEnable(GL_CULL_FACE);
        glCullFace(GL_BACK);
    }
    else
        glDisable(GL_CULL_FACE);

    // Qué se considera cara "de frente": aquella cuyos vértices, vistos en pantalla,
    // van en sentido antihorario (CCW) o en sentido horario (CW). Con culling activo,
    // cambiar a CW hace que desaparezcan las caras de fuera y se vea el interior.
    glFrontFace(sentido == 0 ? GL_CCW : GL_CW);

    // Modo de visualización: triángulos rellenos, solo sus aristas o solo sus vértices
    switch (modo_visual) {
        case MODO_SOLIDO:    glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);  break;
        case MODO_ALAMBRICO: glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);  break;
        case MODO_PUNTOS:    glPolygonMode(GL_FRONT_AND_BACK, GL_POINT); break;
    }

    // ---- Shaders del sombreado elegido
    UsarPrograma(sombreado);

    // ---- Cámara (View) y proyección (Projection)
    CalcularVista();
    CalcularProyeccion();
    glUniformMatrix4fv(uProjectionMatrixLocation, 1, GL_FALSE, glm::value_ptr(projectionMatrix));

    // ---- Luces
    // Los shaders hacen los cálculos en "coordenadas de cámara" (como si la cámara
    // estuviera en el origen), así que la posición de cada foco se pasa también a esas
    // coordenadas multiplicándola por la matriz View.
    float posiciones[NUM_LUCES*3];
    float intensidades[NUM_LUCES];
    for (int i = 0; i < NUM_LUCES; i++) {
        glm::vec4 p = viewMatrix * glm::vec4(luz_posicion[i][0], luz_posicion[i][1], luz_posicion[i][2], 1.0f);
        posiciones[i*3+0] = p.x;
        posiciones[i*3+1] = p.y;
        posiciones[i*3+2] = p.z;
        intensidades[i] = luz_on[i] ? luz_intensidad[i] : 0.0f;    // Apagado = intensidad 0
    }
    glUniform3fv(uLightPosLocation, NUM_LUCES, posiciones);
    glUniform1fv(uLightIntensityLocation, NUM_LUCES, intensidades);
    glUniform1f(uAmbientLocation, luz_ambiente);
    glUniform1f(uAttScaleLocation, att_scale);
    glUniform1i(uUnlitLocation, 0);

    // ---- Escenario (escribe 0 en el stencil: no seleccionable)
    RenderObjects();

    // ---- Coches (cada uno escribe su ID en el stencil)
    RenderCars();

    // ---- Elementos de ayuda (marcador, focos, ejes).
    // glStencilMask(0x00) bloquea la escritura en el stencil: así el marcador no
    // "tapa" el ID del coche en el stencil y la selección sigue funcionando.
    // También se quita el culling para que el anillo se vea desde cualquier lado.
    glStencilMask(0x00);
    glDisable(GL_CULL_FACE);
    DibujarMarcadorSeleccion();
    DibujarFocos();
    DibujarEjes();
    glStencilMask(0xFF);        // Se vuelve a permitir escribir para el próximo fotograma
}

/***************************************** TEscena::Render() *****************/

// Dibuja un fotograma y lo muestra en pantalla (intercambia la imagen oculta por la visible)
void TEscena::Render()
{
    DrawScene();
    glutSwapBuffers();
}

/****************************************************************************************
    Selección de un coche con el ratón (picking 3D) usando el stencil buffer.

    PASOS:
      1. Se redibuja la escena (sin mostrarla) para que el stencil esté actualizado.
      2. Se convierten las coordenadas del ratón a las de OpenGL. GLUT mide la Y desde
         ARRIBA de la ventana y OpenGL desde ABAJO, así que hay que darle la vuelta.
         Se usa la altura REAL de la ventana (no un número fijo), así funciona
         aunque cambie el tamaño de la ventana o del panel de GLUI.
      3. Se comprueba que el clic está dentro de la zona de dibujo (viewport), no
         sobre los paneles.
      4. Se lee el número del stencil en ese píxel: 0 = fondo, 1 = coche 1, 2 = coche 2.
      5. Se actualiza la selección y los controles de la interfaz.
*****************************************************************************************/
void TEscena::Pick3D(int mouse_x, int mouse_y)
{
    if (glutGetWindow() != gui.window_id)
        glutSetWindow(gui.window_id);

    // 1. Redibujar
    DrawScene();

    // 2. Coordenadas del ratón -> coordenadas de OpenGL
    GLint viewport[4];                          // x, y, ancho, alto de la zona de dibujo
    glGetIntegerv(GL_VIEWPORT, viewport);

    const int windowHeight = glutGet(GLUT_WINDOW_HEIGHT);
    const GLint readX = mouse_x;
    const GLint readY = windowHeight - 1 - mouse_y;     // Dar la vuelta a la Y

    // 3. ¿Está el clic dentro de la zona de dibujo?
    GLuint index = 0;
    if (readX >= viewport[0] && readX < viewport[0] + viewport[2] &&
        readY >= viewport[1] && readY < viewport[1] + viewport[3])
    {
        // 4. Leer 1 píxel (1 x 1) del stencil en la posición del ratón
        glReadPixels(readX, readY, 1, 1, GL_STENCIL_INDEX, GL_UNSIGNED_INT, &index);
    }
    else
        return;     // Clic fuera de la zona de dibujo: no se cambia la selección

    // 5. Si el número es de un coche, se selecciona; si no (fondo = 0), se deselecciona
    seleccion = GetCar((int)index) ? (int)index : 0;

    std::cout << "Pick3D (" << mouse_x << ", " << mouse_y << ") -> stencil " << index << std::endl;

    // Mantener la interfaz sincronizada (radio de selección, color y material)
    gui.sel = seleccion;
    gui.SincronizarSeleccion();
}

/****************************************************************************************
    Crea todo el escenario: crea cada objeto, lo coloca en su sitio (sus valores tx,
    ty, tz y ry, que acaban en su matriz Model) y lo añade a la escena.
    Las posiciones vienen de la escena montada en Blender.
*****************************************************************************************/
void TEscena::CrearEscenario()
{
    TPrimitiva *car1 = new TPrimitiva(1, COCHE_ID);
    TPrimitiva *car2 = new TPrimitiva(2, COCHE_ID);
    TPrimitiva *calle = new TPrimitiva(CALLE_ID, CALLE_ID);
    TPrimitiva *arco1 = new TPrimitiva(ARCO_ID, ARCO_ID);
    TPrimitiva *arco2 = new TPrimitiva(ARCO_ID, ARCO_ID);
    TPrimitiva *banco1 = new TPrimitiva(BANCO_ID, BANCO_ID);
    TPrimitiva *banco2 = new TPrimitiva(BANCO_ID, BANCO_ID);
    TPrimitiva *banco3 = new TPrimitiva(BANCO_ID, BANCO_ID);
    TPrimitiva *banco4 = new TPrimitiva(BANCO_ID, BANCO_ID);
    TPrimitiva *banco5 = new TPrimitiva(BANCO_ID, BANCO_ID);
    TPrimitiva *banco6 = new TPrimitiva(BANCO_ID, BANCO_ID);
    TPrimitiva *banco7 = new TPrimitiva(BANCO_ID, BANCO_ID);
    TPrimitiva *banco8 = new TPrimitiva(BANCO_ID, BANCO_ID);
    TPrimitiva *banco9 = new TPrimitiva(BANCO_ID, BANCO_ID);
    TPrimitiva *banco10 = new TPrimitiva(BANCO_ID, BANCO_ID);
    TPrimitiva *banco11 = new TPrimitiva(BANCO_ID, BANCO_ID);
    TPrimitiva *banco12 = new TPrimitiva(BANCO_ID, BANCO_ID);
    TPrimitiva *casa1_1 = new TPrimitiva(CASA1_ID, CASA1_ID);
    TPrimitiva *casa1_2 = new TPrimitiva(CASA1_ID, CASA1_ID);
    TPrimitiva *casa2_1 = new TPrimitiva(CASA2_ID, CASA2_ID);
    TPrimitiva *casa2_2 = new TPrimitiva(CASA2_ID, CASA2_ID);
    TPrimitiva *casa2_3 = new TPrimitiva(CASA2_ID, CASA2_ID);
    TPrimitiva *casa2_4 = new TPrimitiva(CASA2_ID, CASA2_ID);
    TPrimitiva *casa2_5 = new TPrimitiva(CASA2_ID, CASA2_ID);
    TPrimitiva *farola1 = new TPrimitiva(FAROLA_ID, FAROLA_ID);
    TPrimitiva *farola2 = new TPrimitiva(FAROLA_ID, FAROLA_ID);
    TPrimitiva *farola3 = new TPrimitiva(FAROLA_ID, FAROLA_ID);
    TPrimitiva *farola4 = new TPrimitiva(FAROLA_ID, FAROLA_ID);
    TPrimitiva *farola5 = new TPrimitiva(FAROLA_ID, FAROLA_ID);
    TPrimitiva *farola6 = new TPrimitiva(FAROLA_ID, FAROLA_ID);
    TPrimitiva *farola7 = new TPrimitiva(FAROLA_ID, FAROLA_ID);
    TPrimitiva *farola8 = new TPrimitiva(FAROLA_ID, FAROLA_ID);
    TPrimitiva *farola9 = new TPrimitiva(FAROLA_ID, FAROLA_ID);
    TPrimitiva *farola10 = new TPrimitiva(FAROLA_ID, FAROLA_ID);
    TPrimitiva *farola11 = new TPrimitiva(FAROLA_ID, FAROLA_ID);
    TPrimitiva *farola12 = new TPrimitiva(FAROLA_ID, FAROLA_ID);
    TPrimitiva *farola13 = new TPrimitiva(FAROLA_ID, FAROLA_ID);
    TPrimitiva *farola14 = new TPrimitiva(FAROLA_ID, FAROLA_ID);
    TPrimitiva *farola15 = new TPrimitiva(FAROLA_ID, FAROLA_ID);
    TPrimitiva *farola16 = new TPrimitiva(FAROLA_ID, FAROLA_ID);
    TPrimitiva *farola17 = new TPrimitiva(FAROLA_ID, FAROLA_ID);
    TPrimitiva *mesa1 = new TPrimitiva(MESA_ID, MESA_ID);
    TPrimitiva *mesa2 = new TPrimitiva(MESA_ID, MESA_ID);
    TPrimitiva *mesa3 = new TPrimitiva(MESA_ID, MESA_ID);
    TPrimitiva *plaza = new TPrimitiva(PLAZA_ID, PLAZA_ID);
    TPrimitiva *teatro = new TPrimitiva(TEATRO_ID, TEATRO_ID);
    TPrimitiva *templo = new TPrimitiva(TEMPLO_ID, TEMPLO_ID);
    TPrimitiva *vaya1 = new TPrimitiva(VAYA_ID, VAYA_ID);
    TPrimitiva *vaya2 = new TPrimitiva(VAYA_ID, VAYA_ID);
    TPrimitiva *vaya3 = new TPrimitiva(VAYA_ID, VAYA_ID);

    car1->tx = -2.04;
    car1->ty = 0.185;
    car1->tz = -27.859;

    car2->colores[0][0] = 0.1;
    car2->colores[0][1] = 0.4;
    car2->colores[0][2] = 0.9;
    car2->colores[0][3] = 1.0;
    car2->tx = 1.326;
    car2->ty = 0.185;
    car2->tz = -27.859;

    // Posiciones de la escena de Blender: tx = X, ty = Z - 5.1 (altura del suelo), tz = -Y, ry = rotación Z
    calle->tx = 3.221;
    calle->ty = -0.215;
    calle->tz = -1.36;

    arco1->tx = -12.488;
    arco1->ty = 2.209;
    arco1->tz = -26.572;

    arco2->tx = 6.468;
    arco2->ty = 2.209;
    arco2->tz = -26.572;

    banco1->tx = -8.678;
    banco1->ty = 0.335;
    banco1->tz = 12.811;

    banco2->tx = -8.678;
    banco2->ty = 0.335;
    banco2->tz = 19.486;

    banco3->tx = -8.678;
    banco3->ty = 0.335;
    banco3->tz = 25.509;

    banco4->tx = -12.745;
    banco4->ty = 0.335;
    banco4->tz = 10.258;
    banco4->ry = 90.0;

    banco5->tx = -19.15;
    banco5->ty = 0.335;
    banco5->tz = 10.258;
    banco5->ry = 90.0;

    banco6->tx = -24.551;
    banco6->ty = 0.335;
    banco6->tz = 10.258;
    banco6->ry = 90.0;

    banco7->tx = 7.051;
    banco7->ty = 0.335;
    banco7->tz = 12.811;

    banco8->tx = 7.051;
    banco8->ty = 0.335;
    banco8->tz = 21.937;

    banco9->tx = 29.737;
    banco9->ty = 0.335;
    banco9->tz = 10.258;
    banco9->ry = 90.0;

    banco10->tx = -14.46;
    banco10->ty = 0.335;
    banco10->tz = -5.46;
    banco10->ry = 90.0;

    banco11->tx = -7.417;
    banco11->ty = 0.335;
    banco11->tz = -6.734;

    banco12->tx = -7.417;
    banco12->ty = 0.335;
    banco12->tz = -10.87;

    casa1_1->tx = -23.437;
    casa1_1->ty = 3.07;
    casa1_1->tz = -6.524;
    casa1_1->ry = -93.3;

    casa1_2->tx = -10.785;
    casa1_2->ty = 3.07;
    casa1_2->tz = -6.524;
    casa1_2->ry = -93.3;

    casa2_1->tx = -17.447;
    casa2_1->ty = 1.624;
    casa2_1->tz = -5.89;
    casa2_1->ry = -90.0;

    casa2_2->tx = -18.86;
    casa2_2->ty = 1.624;
    casa2_2->tz = -12.075;
    casa2_2->ry = 90.0;

    casa2_3->tx = -23.333;
    casa2_3->ty = 1.624;
    casa2_3->tz = -12.075;
    casa2_3->ry = 90.0;

    casa2_4->tx = -14.908;
    casa2_4->ty = 1.624;
    casa2_4->tz = -12.075;
    casa2_4->ry = 90.0;

    casa2_5->tx = -10.755;
    casa2_5->ty = 1.624;
    casa2_5->tz = -12.075;
    casa2_5->ry = 90.0;

    farola1->tx = 4.598;
    farola1->ty = 2.723;
    farola1->tz = -2.734;

    farola2->tx = 4.598;
    farola2->ty = 2.723;
    farola2->tz = -15.168;

    farola3->tx = 24.579;
    farola3->ty = 2.723;
    farola3->tz = -15.168;

    farola4->tx = 24.579;
    farola4->ty = 2.723;
    farola4->tz = -2.472;

    farola5->tx = 11.661;
    farola5->ty = 2.465;
    farola5->tz = 11.279;

    farola6->tx = 15.972;
    farola6->ty = 2.465;
    farola6->tz = 8.934;

    farola7->tx = 6.758;
    farola7->ty = 2.465;
    farola7->tz = 26.794;

    farola8->tx = 31.845;
    farola8->ty = 2.465;
    farola8->tz = 10.147;

    farola9->tx = -11.476;
    farola9->ty = 2.465;
    farola9->tz = 26.794;

    farola10->tx = -9.618;
    farola10->ty = 2.465;
    farola10->tz = 10.237;

    farola11->tx = -23.307;
    farola11->ty = 2.465;
    farola11->tz = 23.27;

    farola12->tx = -9.618;
    farola12->ty = 2.465;
    farola12->tz = -9.79;

    farola13->tx = 31.845;
    farola13->ty = 2.465;
    farola13->tz = -28.592;

    farola14->tx = 24.928;
    farola14->ty = 2.465;
    farola14->tz = -28.592;

    farola15->tx = 18.123;
    farola15->ty = 2.465;
    farola15->tz = -28.592;

    farola16->tx = -16.243;
    farola16->ty = 2.465;
    farola16->tz = -28.592;

    farola17->tx = -24.246;
    farola17->ty = 2.465;
    farola17->tz = -28.592;

    mesa1->tx = -16.395;
    mesa1->ty = 0.629;
    mesa1->tz = 18.117;

    mesa2->tx = -10.091;
    mesa2->ty = 0.543;
    mesa2->tz = -28.635;

    mesa3->tx = 8.683;
    mesa3->ty = 0.543;
    mesa3->tz = -28.635;

    plaza->tx = -16.349;
    plaza->ty = 3.056;
    plaza->tz = 18.07;

    teatro->tx = 17.608;
    teatro->ty = 0.158;
    teatro->tz = 19.088;
    teatro->ry = -157.2;

    templo->tx = 14.574;
    templo->ty = 2.811;
    templo->tz = -8.728;
    templo->ry = -180.0;

    vaya1->tx = -13.147;
    vaya1->ty = 0.297;
    vaya1->tz = -7.663;

    vaya2->tx = -20.945;
    vaya2->ty = 0.297;
    vaya2->tz = -7.663;

    vaya3->tx = -7.952;
    vaya3->ty = 0.297;
    vaya3->tz = -8.796;

    // Añadir objetos
    AddObject(calle);
    AddObject(arco1);
    AddObject(arco2);
    AddObject(banco1);
    AddObject(banco2);
    AddObject(banco3);
    AddObject(banco4);
    AddObject(banco5);
    AddObject(banco6);
    AddObject(banco7);
    AddObject(banco8);
    AddObject(banco9);
    AddObject(banco10);
    AddObject(banco11);
    AddObject(banco12);
    AddObject(casa1_1);
    AddObject(casa1_2);
    AddObject(casa2_1);
    AddObject(casa2_2);
    AddObject(casa2_3);
    AddObject(casa2_4);
    AddObject(casa2_5);
    AddObject(farola1);
    AddObject(farola2);
    AddObject(farola3);
    AddObject(farola4);
    AddObject(farola5);
    AddObject(farola6);
    AddObject(farola7);
    AddObject(farola8);
    AddObject(farola9);
    AddObject(farola10);
    AddObject(farola11);
    AddObject(farola12);
    AddObject(farola13);
    AddObject(farola14);
    AddObject(farola15);
    AddObject(farola16);
    AddObject(farola17);
    AddObject(mesa1);
    AddObject(mesa2);
    AddObject(mesa3);
    AddObject(plaza);
    AddObject(teatro);
    AddObject(templo);
    AddObject(vaya1);
    AddObject(vaya2);
    AddObject(vaya3);

    // Añadir coches
    AddCar(car1);
    AddCar(car2);

    // Los controles del coche seleccionado muestran sus valores iniciales
    gui.SincronizarSeleccion();
}


//************************************************************** Clase TGui

// Constructor: valores iniciales de las variables que usan los controles de GLUI
TGui::TGui()
{
    sel = 1;                    // Coche 1 seleccionado al arrancar
    enable_panel2 = 1;
    car_color[0] = car_color[1] = car_color[2] = 0.5f;
    car_material = MAT_PINTURA;

    // El editor de focos empieza mostrando el foco 1
    foco_sel = 0;
    foco_on = 1;
    foco_intensidad = luz_intensidad_c[0];
    memcpy(foco_posicion, luz_posicion_c[0], 3*sizeof(float));

    glui = glui2 = NULL;
    radio = NULL;
    obj_panel = car_panel = NULL;
    view_rot = NULL;
    obl_alfa_spinner = obl_L_spinner = NULL;
    foco_spinner = NULL;

    boton = -1;                 // Ningún botón del ratón pulsado
    modificadores = 0;
    down_x = down_y = last_x = last_y = 0;
    arrastrado = false;
}

// GLUI necesita una función normal (no un método de clase) como callback;
// esta simplemente reenvía la llamada a gui.ControlCallback
void controlCallback(int control)
{
    gui.ControlCallback(control);
}

/****************************************************************************************
    Crea la interfaz.

    Cómo funciona GLUI: cada control se enlaza a una variable ("live variable").
    Cuando el usuario cambia el control, GLUI escribe el nuevo valor directamente en
    esa variable (por ejemplo, el radio "Camara" escribe en escena.camara). Si además
    se le da un ID y controlCallback, se llama a ControlCallback(ID) para hacer algo
    extra en ese momento.

    Panel derecho en 2 columnas:
      Columna 1: Selección, Coche seleccionado, Cámara, Proyección, Visualización
      Columna 2: Iluminación (sombreado, ambiente, focos), Opciones y botones
    Panel inferior: rotación y traslación de la cámara libre (los del código base).
*****************************************************************************************/
void TGui::Init(int main_window) {

    printf( "GLUI version: %3.2f\n", GLUI_Master.get_version() );

    window_id = main_window;

    /*** Crea la ventana lateral (a la derecha) ***/
    glui = GLUI_Master.create_glui_subwindow( window_id, GLUI_SUBWINDOW_RIGHT );

    //======================================================== Columna 1

    // ---- Selección del coche. Está sincronizada con la selección por ratón:
    // si se hace clic en un coche, este radio cambia (ver SincronizarSeleccion).
    GLUI_Panel *panel0 = new GLUI_Panel(glui, "Seleccion");
    radio = new GLUI_RadioGroup(panel0, &sel, SEL_ID, controlCallback);
    new GLUI_RadioButton(radio, "NINGUNO");     // valor 0
    new GLUI_RadioButton(radio, "COCHE 1");     // valor 1 (= ID del coche 1)
    new GLUI_RadioButton(radio, "COCHE 2");     // valor 2 (= ID del coche 2)

    // ---- Color (rojo, verde, azul entre 0 y 1) y material de la carrocería del
    // coche seleccionado
    car_panel = new GLUI_Rollout(glui, "Coche seleccionado", true);
    GLUI_Spinner *sp;
    sp = new GLUI_Spinner(car_panel, "Rojo:",  &car_color[0], COLOR_COCHE_ID, controlCallback);
    sp->set_float_limits(0.0, 1.0);
    sp = new GLUI_Spinner(car_panel, "Verde:", &car_color[1], COLOR_COCHE_ID, controlCallback);
    sp->set_float_limits(0.0, 1.0);
    sp = new GLUI_Spinner(car_panel, "Azul:",  &car_color[2], COLOR_COCHE_ID, controlCallback);
    sp->set_float_limits(0.0, 1.0);
    GLUI_Listbox *lbMat = new GLUI_Listbox(car_panel, "Material:", &car_material, MATERIAL_COCHE_ID, controlCallback);
    for (int i = 0; i < NUM_MATERIALES; i++)
        lbMat->add_item(i, materiales[i].nombre);
    new GLUI_StaticText(car_panel, "Flechas: mover y girar");

    // ---- Cámaras (escribe directamente en escena.camara)
    GLUI_Panel *pcam = new GLUI_Panel(glui, "Camara");
    GLUI_RadioGroup *rcam = new GLUI_RadioGroup(pcam, &escena.camara, CAMARA_ID, controlCallback);
    new GLUI_RadioButton(rcam, "Libre (manual)");
    new GLUI_RadioButton(rcam, "Seguimiento");
    new GLUI_RadioButton(rcam, "Aerea");

    // ---- Las 12 proyecciones/vistas (escribe en escena.proyeccion)
    GLUI_Panel *pproy = new GLUI_Panel(glui, "Proyeccion / vista");
    GLUI_Listbox *lbProy = new GLUI_Listbox(pproy, "", &escena.proyeccion, PROYECCION_ID, controlCallback);
    lbProy->add_item(PROY_PERSP_1PF,  "Persp. frontal (1PF)");
    lbProy->add_item(PROY_PERSP_2PF,  "Persp. angular (2PF)");
    lbProy->add_item(PROY_PERSP_3PF,  "Persp. elevada (3PF)");
    lbProy->add_item(PROY_PLANTA,     "Planta");
    lbProy->add_item(PROY_ALZADO,     "Alzado");
    lbProy->add_item(PROY_PERFIL,     "Perfil");
    lbProy->add_item(PROY_ISOMETRICA, "Isometrica");
    lbProy->add_item(PROY_DIMETRICA,  "Dimetrica");
    lbProy->add_item(PROY_TRIMETRICA, "Trimetrica");
    lbProy->add_item(PROY_CABALLERA,  "Caballera");
    lbProy->add_item(PROY_CABINET,    "Cabinet");
    lbProy->add_item(PROY_OBLICUA,    "Oblicua general");
    // Ángulo y reducción de la oblicua general (solo se activan con esa vista)
    obl_alfa_spinner = new GLUI_Spinner(pproy, "Angulo alfa:", &escena.obl_alfa);
    obl_alfa_spinner->set_float_limits(0.0, 360.0);
    obl_L_spinner = new GLUI_Spinner(pproy, "Reduccion L:", &escena.obl_L);
    obl_L_spinner->set_float_limits(0.0, 2.0);
    obl_alfa_spinner->disable();
    obl_L_spinner->disable();
    new GLUI_Checkbox(pproy, "Ejes globales (XYZ=RGB)", &escena.show_ejes);

    // ---- Características de visualización (se aplican en TEscena::DrawScene)
    obj_panel = new GLUI_Rollout(glui, "Visualizacion", true );
    GLUI_Panel *pmodo = new GLUI_Panel(obj_panel, "Modo");
    GLUI_RadioGroup *rmodo = new GLUI_RadioGroup(pmodo, &escena.modo_visual, VISUALIZACION_ID, controlCallback);
    new GLUI_RadioButton(rmodo, "Solido");
    new GLUI_RadioButton(rmodo, "Alambrico");
    new GLUI_RadioButton(rmodo, "Puntos");
    new GLUI_Checkbox( obj_panel, "Z Buffer", &escena.z_buffer, VISUALIZACION_ID, controlCallback );
    new GLUI_Checkbox( obj_panel, "Culling", &escena.culling, VISUALIZACION_ID, controlCallback );
    GLUI_Panel *psent = new GLUI_Panel(obj_panel, "Caras frontales");
    GLUI_RadioGroup *rsent = new GLUI_RadioGroup(psent, &escena.sentido, VISUALIZACION_ID, controlCallback);
    new GLUI_RadioButton(rsent, "CCW (antihorario)");
    new GLUI_RadioButton(rsent, "CW (horario)");

    //======================================================== Columna 2
    new GLUI_Column(glui, true);

    // ---- Iluminación
    GLUI_Rollout *roll_lights = new GLUI_Rollout(glui, "Iluminacion", true );

    // Tipo de sombreado: elige cuál de los 3 programas de shaders se usa
    GLUI_Panel *psomb = new GLUI_Panel(roll_lights, "Sombreado");
    GLUI_RadioGroup *rsomb = new GLUI_RadioGroup(psomb, &escena.sombreado, VISUALIZACION_ID, controlCallback);
    new GLUI_RadioButton(rsomb, "Plano");
    new GLUI_RadioButton(rsomb, "Gouraud");
    new GLUI_RadioButton(rsomb, "Phong");

    // Intensidad de la luz ambiental (0 = nada, 1 = máxima)
    sp = new GLUI_Spinner(roll_lights, "Luz ambiente:", &escena.luz_ambiente);
    sp->set_float_limits(0.0, 1.0);

    // Editor de los 3 focos: para no ocupar tanto espacio hay un solo grupo de
    // controles. En "Editar" se elige el foco y los controles muestran/modifican
    // los valores de ese foco.
    GLUI_Panel *pfoco = new GLUI_Panel(roll_lights, "Focos de luz");
    GLUI_Listbox *lbFoco = new GLUI_Listbox(pfoco, "Editar:", &foco_sel, FOCO_SEL_ID, controlCallback);
    for (int i = 0; i < NUM_LUCES; i++) {
        char nombre[32];
        sprintf(nombre, "Foco %d", i + 1);
        lbFoco->add_item(i, nombre);
    }
    new GLUI_Checkbox(pfoco, "Encendido", &foco_on, FOCO_EDIT_ID, controlCallback);
    foco_spinner = new GLUI_Spinner(pfoco, "Intensidad:", &foco_intensidad, FOCO_EDIT_ID, controlCallback);
    foco_spinner->set_float_limits(0.0, 2.0);
    // Posición en los 3 ejes, dentro de los límites definidos al principio del fichero
    sp = new GLUI_Spinner(pfoco, "Posicion X:", &foco_posicion[0], FOCO_EDIT_ID, controlCallback);
    sp->set_float_limits(-LUZ_LIMITE_XZ, LUZ_LIMITE_XZ);
    sp = new GLUI_Spinner(pfoco, "Posicion Y:", &foco_posicion[1], FOCO_EDIT_ID, controlCallback);
    sp->set_float_limits(LUZ_LIMITE_Y_MIN, LUZ_LIMITE_Y_MAX);
    sp = new GLUI_Spinner(pfoco, "Posicion Z:", &foco_posicion[2], FOCO_EDIT_ID, controlCallback);
    sp->set_float_limits(-LUZ_LIMITE_XZ, LUZ_LIMITE_XZ);
    new GLUI_Checkbox(roll_lights, "Mostrar focos", &escena.show_focos);

    /***  Rollout de Opciones (cerrado al principio) ***/
    GLUI_Rollout *options = new GLUI_Rollout(glui, "Opciones", false );
    new GLUI_Checkbox( options, "Dibujar Coche", &escena.show_car );
    new GLUI_Checkbox( options, "Dibujar Ruedas", &escena.show_wheels );
    new GLUI_Checkbox( options, "Dibujar Escenario", &escena.show_road );

    /*** Botones ***/
    new GLUI_StaticText( glui, "" );
    new GLUI_Checkbox( glui, "Permitir Movimiento", &enable_panel2 );   // Permite mover la cámara libre
    new GLUI_Button( glui, "Resetear Posicion", RESET_ID, controlCallback );

    // Pequeña ayuda de los controles del ratón
    new GLUI_StaticText( glui, "Raton: Izq rota, Mayus+Izq" );
    new GLUI_StaticText( glui, "traslada, Der zoom (Ctrl: Z)" );
    new GLUI_StaticText( glui, "Clic: seleccionar coche" );

    /****** Botón de salir *****/
    new GLUI_Button( glui, "Salir", 0,(GLUI_Update_CB)exit );

    // Crea la subventana inferior
    glui2 = GLUI_Master.create_glui_subwindow( window_id, GLUI_SUBWINDOW_BOTTOM );

    /**** Enlaza las ventanas de GLUI con la ventana de dibujo ******/
    glui->set_main_gfx_window( window_id );
    glui2->set_main_gfx_window( window_id );

    // Controles del código base para mover la cámara libre (modifican view_rotate,
    // view_position y scale; nunca la geometría de la escena)
    view_rot = new GLUI_Rotation(glui2, "Rotacion Escena", escena.view_rotate );
    view_rot->set_spin( 1.0 );
    new GLUI_Column( glui2, false );
    GLUI_Translation *trans_xy = new GLUI_Translation(glui2, "Traslacion Escena XY", GLUI_TRANSLATION_XY, escena.view_position );
    trans_xy->set_speed( .05 );     // Más rápido que antes porque la cámara empieza más lejos
    new GLUI_Column( glui2, false );
    GLUI_Translation *trans_x =  new GLUI_Translation(glui2, "Traslacion Escena X", GLUI_TRANSLATION_X, escena.view_position );
    trans_x->set_speed( .05 );
    new GLUI_Column( glui2, false );
    GLUI_Translation *trans_y = new GLUI_Translation( glui2, "Traslacion Escena Y", GLUI_TRANSLATION_Y, &escena.view_position[1] );
    trans_y->set_speed( .05 );
    new GLUI_Column( glui2, false );
    GLUI_Translation *trans_z = new GLUI_Translation( glui2, "Traslacion Escena Z", GLUI_TRANSLATION_Z, &escena.scale );
    trans_z->set_speed( .005 );
}

/****************************************************************************************
    Hace que la interfaz muestre la selección actual: marca el radio del coche
    correcto y carga su color y su material en los controles.
    Se llama al seleccionar con el ratón y al seleccionar desde el radio.
*****************************************************************************************/
void TGui::SincronizarSeleccion()
{
    sel = escena.seleccion;
    if (radio) radio->set_int_val(sel);

    TPrimitiva *car = escena.GetCar(escena.seleccion);
    if (car) {
        car_color[0] = car->colores[0][0];
        car_color[1] = car->colores[0][1];
        car_color[2] = car->colores[0][2];
        car_material = car->material;
    }
    // Hace que todos los controles de GLUI vuelvan a leer sus variables
    if (glui) GLUI_Master.sync_live_all();
}

/****************************************************************************************
    Copia los valores del foco elegido en "Editar" a los controles de edición
*****************************************************************************************/
void TGui::SincronizarFoco()
{
    int i = foco_sel;
    foco_on         = escena.luz_on[i];
    foco_intensidad = escena.luz_intensidad[i];
    memcpy(foco_posicion, escena.luz_posicion[i], 3*sizeof(float));

    // Si el foco está apagado, su intensidad no se puede tocar
    if (foco_spinner) {
        if (foco_on) foco_spinner->enable();
        else         foco_spinner->disable();
    }
    if (glui) GLUI_Master.sync_live_all();
}

/**************************************** TGui::ControlCallback() *******************
    Se ejecuta cuando el usuario cambia un control que tiene un ID.
    "control" dice qué control ha sido.
*************************************************************************************/

void TGui::ControlCallback( int control )
{
    switch (control) {
        case FOCO_SEL_ID: {         // Se elige otro foco en "Editar": mostrar sus valores
            SincronizarFoco();
            break;
        }
        case FOCO_EDIT_ID: {        // Se cambia algo del foco: guardarlo en la escena
            int i = foco_sel;
            escena.luz_on[i]         = foco_on;
            escena.luz_intensidad[i] = foco_intensidad;
            memcpy(escena.luz_posicion[i], foco_posicion, 3*sizeof(float));
            if (foco_on) foco_spinner->enable();
            else         foco_spinner->disable();
            break;
        }
        case COLOR_COCHE_ID: {      // Nuevo color para la carrocería del coche seleccionado
            TPrimitiva *car = escena.GetCar(escena.seleccion);
            if (car) {
                car->colores[0][0] = car_color[0];
                car->colores[0][1] = car_color[1];
                car->colores[0][2] = car_color[2];
            }
            break;
        }
        case MATERIAL_COCHE_ID: {   // Nuevo material para la carrocería del coche seleccionado
            TPrimitiva *car = escena.GetCar(escena.seleccion);
            if (car) car->material = car_material;
            break;
        }
        case PROYECCION_ID: {
            // Al cambiar de vista se quita la rotación/traslación que hubiera hecho el
            // usuario, para ver la vista predefinida "limpia"
            escena.ResetVista();
            // Los controles de la oblicua general solo se pueden usar con esa vista
            if (escena.proyeccion == PROY_OBLICUA) {
                obl_alfa_spinner->enable();
                obl_L_spinner->enable();
            } else {
                obl_alfa_spinner->disable();
                obl_L_spinner->disable();
            }
            break;
        }
        case ENABLE_ID: {
            glui2->enable();
            break;
        }
        case DISABLE_ID: {
            glui2->disable();
            break;
        }
        case RESET_ID: {            // Botón "Resetear Posicion"
            escena.ResetVista();
            break;
        }
        case SEL_ID: {              // Se ha elegido un coche en el radio "Seleccion"
            escena.seleccion = sel;
            SincronizarSeleccion();
            //GLUI_Master.SetFocus(true);
            glutSetWindow( glui->get_glut_window_id() );
            break;
        }
        // CAMARA_ID y VISUALIZACION_ID no necesitan hacer nada aquí: GLUI ya ha
        // escrito el valor en la variable de la escena y DrawScene() lo aplica en el
        // siguiente fotograma.
  } // switch
}

/***************************************** TGui::Idle() ***********
    Se ejecuta continuamente cuando el programa no está haciendo otra cosa.
    Pide redibujar la escena constantemente (por eso la flecha del marcador se anima).
*******************************************************************/

void TGui::Idle( void )
{
  /* Según la especificación de GLUT, durante el idle la ventana activa no está
     definida, así que hay que seleccionar la ventana principal */
  if ( glutGetWindow() != window_id )
    glutSetWindow(window_id);

    if (enable_panel2)
        glui2->enable();
    else
        glui2->disable();

  glutPostRedisplay();
}

/**************************************** TGui::reshape() *************
    Se ejecuta cuando cambia el tamaño de la ventana.
*********************************************************************/

void TGui::Reshape( int xx, int yy )
{
    // Zona de dibujo = ventana menos los paneles de GLUI
    int x, y, ancho, alto;
    GLUI_Master.get_viewport_area( &x, &y, &ancho, &alto );
    glViewport( x, y, ancho, alto );

    // Relación de aspecto (ancho / alto) para que la imagen no se deforme.
    // Al minimizar la ventana el ancho y el alto pasan a 0: se fuerzan a 1 para no
    // dividir entre 0 ni obtener un aspecto 0 (la matriz de proyección se llenaría
    // de valores infinitos).
    if (ancho <= 0) ancho = 1;
    if (alto <= 0) alto = 1;
    escena.xy_aspect = (float)ancho / (float)alto;
    // La matriz de proyección se recalcula en cada fotograma (TEscena::CalcularProyeccion)

    glutPostRedisplay();
}

/***************************************** gui::motion() **********
    Se ejecuta al mover el ratón con un botón pulsado sobre la escena.
    Controla la cámara libre:
      - Botón izquierdo:          rotar la vista (con Ctrl: rotar alrededor del eje Z)
      - Mayús + botón izquierdo:  trasladar en X e Y (con Ctrl: en Z, acercar/alejar)
      - Botón derecho:            zoom / escalado (con Ctrl: trasladar en Z)
    Solo se modifican las variables de la cámara (View); la geometría de la escena
    nunca cambia.
*******************************************************************/

void TGui::Motion(int x, int y )
{
    // Cuánto se ha movido el ratón desde la última vez (en píxeles)
    int dx = x - last_x;
    int dy = y - last_y;
    last_x = x;
    last_y = y;

    if (boton < 0) return;      // Ningún botón pulsado

    // Si el ratón se ha movido más de 5 píxeles desde que se pulsó, es un arrastre
    // (no un clic), y por tanto no se seleccionará nada al soltar. El margen evita
    // que un pequeño temblor de la mano impida seleccionar un coche.
    if (abs(x - down_x) + abs(y - down_y) > 5) arrastrado = true;
    if (!arrastrado || !enable_panel2) return;

    // Teclas Ctrl y Mayús (se guardaron al pulsar el botón, porque GLUT solo
    // permite consultarlas en ese momento)
    bool ctrl  = (modificadores & GLUT_ACTIVE_CTRL)  != 0;
    bool shift = (modificadores & GLUT_ACTIVE_SHIFT) != 0;

    // Velocidad de traslación: cuanto más lejos está la cámara, más rápido se mueve
    float k = 0.002f * fabs(escena.view_position[2]);
    if (k < 0.01f) k = 0.01f;

    if (boton == GLUT_LEFT_BUTTON && shift) {
        // ---- TRASLACIÓN
        if (ctrl)
            escena.view_position[2] -= dy * k;          // Eje Z: acercar / alejar
        else {
            escena.view_position[0] += dx * k;          // Eje X: izquierda / derecha
            escena.view_position[1] -= dy * k;          // Eje Y: arriba / abajo
        }
    }
    else if (boton == GLUT_LEFT_BUTTON) {
        // ---- ROTACIÓN: se crea un pequeño giro con lo que se ha movido el ratón
        // (medio grado por píxel) y se acumula al giro que ya había
        glm::mat4 R = glm::make_mat4(escena.view_rotate);
        glm::mat4 inc(1.0f);
        if (ctrl)
            inc = glm::rotate(inc, glm::radians(dx * 0.5f), glm::vec3(0, 0, 1));    // Girar sobre Z
        else {
            inc = glm::rotate(inc, glm::radians(dx * 0.5f), glm::vec3(0, 1, 0));    // Ratón horizontal: girar sobre Y
            inc = glm::rotate(inc, glm::radians(dy * 0.5f), glm::vec3(1, 0, 0));    // Ratón vertical: girar sobre X
        }
        R = inc * R;    // El giro nuevo se aplica respecto a los ejes de la cámara
        memcpy(escena.view_rotate, glm::value_ptr(R), 16*sizeof(float));
    }
    else if (boton == GLUT_RIGHT_BUTTON) {
        if (ctrl)
            escena.view_position[2] -= dy * k;          // Trasladar en Z
        else {
            // ---- ZOOM: mover el ratón hacia arriba amplía, hacia abajo reduce
            escena.scale *= (1.0f - dy * 0.01f);
            if (escena.scale < 1.0f)    escena.scale = 1.0f;
            if (escena.scale > 2000.0f) escena.scale = 2000.0f;
        }
    }

    // Para que los controles de GLUI muestren lo mismo que la cámara. La bola de
    // rotación guarda además su propio giro interno, así que se le copia también el
    // nuevo valor; si no, al volver a usar la bola, "saltaría" al giro anterior.
    GLUI_Master.sync_live_all();
    if (view_rot) view_rot->copy_float_array_to_ball();
    glutPostRedisplay();
}

/***************************************** gui::Mouse() **********
    Se ejecuta al pulsar o soltar un botón del ratón sobre la escena.

    - Al PULSAR se guarda qué botón es, las teclas Ctrl/Mayús y dónde está el ratón.
    - Al SOLTAR el botón izquierdo, si el ratón no se ha arrastrado (es un clic
      "limpio"), se intenta seleccionar el coche que hay debajo (Pick3D).
      Así la selección se hace una sola vez por clic y arrastrar para girar la
      cámara no cambia la selección.
*******************************************************************/

void TGui::Mouse(int button, int button_state, int x, int y )
{
    if (button_state == GLUT_DOWN) {
        boton = button;
        modificadores = glutGetModifiers();
        down_x = last_x = x;
        down_y = last_y = y;
        arrastrado = false;
    }
    else {
        if (button == GLUT_LEFT_BUTTON && boton == GLUT_LEFT_BUTTON && !arrastrado)
            escena.Pick3D(x, y);
        boton = -1;
    }
}
