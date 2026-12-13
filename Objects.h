
/***************************************************************************************

    CarGL (Objects.h)

    Grado en Ingeniería Multimedia.
    Práctica de Gráficos por Computador.
    OpenGL con Shaders.
  --------------------------------------------------------------------------------------

    2012 - 2022 (C) Juan Antonio Puchol García (puchol@dccia.ua.es)

    Declaraciones de las clases de la práctica (el código está en Objects.cpp):
      - TPrimitiva : un objeto de la escena (edificio, farola, coche...)
      - TEscena    : la escena completa (objetos, cámara, luces, estado de OpenGL)
      - TGui       : la interfaz gráfica (GLUI) y el ratón

****************************************************************************************/

//---------------------------------------------------------------------------
#ifndef ObjectsH
#define ObjectsH
//---------------------------------------------------------------------------

#define GLEW_STATIC

#include "Shader.h"
#include "Program.h"

#include <GL/glui.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

// Identificadores de TIPO de objeto: deciden qué modelo .3ds se carga
#define ARCO_ID             11
#define BANCO_ID            12
#define CALLE_ID            13
#define CASA1_ID            14
#define CASA2_ID            15
#define FAROLA_ID           16
#define MESA_ID             17
#define PLAZA_ID            18
#define RUEDA_ID            19
#define TEATRO_ID           20
#define VAYA_ID             21
#define TEMPLO_ID           22

#define COCHE_ID	        500

// Identificadores de los controles de la interfaz. Cuando el usuario cambia un
// control, GLUI llama a TGui::ControlCallback con este número para saber cuál fue.
#define FOCO_SEL_ID          200     // Se ha elegido otro foco en "Editar"
#define FOCO_EDIT_ID         201     // Se ha cambiado algún valor del foco

#define ENABLE_ID            300
#define DISABLE_ID           301

#define RESET_ID             400     // Botón "Resetear Posicion"

#define SEL_ID               500     // Radio de selección de coche

#define COLOR_COCHE_ID       600     // Spinners Rojo / Verde / Azul de la carrocería
#define MATERIAL_COCHE_ID    601     // Lista de materiales de la carrocería
#define CAMARA_ID            602     // Radio de cámaras
#define PROYECCION_ID        603     // Lista de proyecciones
#define VISUALIZACION_ID     604     // Modo, z-buffer, culling, sentido y sombreado

// Datos del formato 3DS (x, y, z, A, B, C, u, v)
#define POSITION_COMPONENT_COUNT    3
#define NORMAL_COMPONENT_COUNT      3
#define UV_COMPONENT_COUNT          2
// Cálculo del stride (3+3+2)*4 = 8*4 = 32 bytes por vértice
#define STRIDE                      32

// Nombre de los attributes (datos que llegan al shader para CADA vértice).
// Deben escribirse exactamente igual que en los shaders.
#define A_POSITION  "a_Position"
#define A_NORMAL    "a_Normal"

// Nombre de los uniforms (datos que llegan al shader iguales para todo el objeto).
#define U_PROJECTIONMATRIX      "u_ProjectionMatrix"   // Matriz Projection
#define U_MVMATRIX              "u_MVMatrix"           // Matriz View * Model
#define U_COLOR                 "u_Color"              // Color del objeto
#define U_UNLIT                 "u_Unlit"              // 1 = pintar sin iluminación (marcadores, ejes)
#define U_MAT_AMBIENT           "u_MatAmbient"         // Material: ka
#define U_MAT_DIFFUSE           "u_MatDiffuse"         // Material: kd
#define U_MAT_SPECULAR          "u_MatSpecular"        // Material: ks
#define U_SHININESS             "u_Shininess"          // Material: n (concentración del brillo)
#define U_LIGHTPOS              "u_LightPos"           // Posición de los 3 focos
#define U_LIGHTINTENSITY        "u_LightIntensity"     // Intensidad de los 3 focos
#define U_AMBIENT               "u_Ambient"            // Intensidad de la luz ambiental
#define U_ATTSCALE              "u_AttScale"           // Corrección del zoom en la atenuación

// ---------------------------------------------------------------- Geometría del coche
// Medidas sacadas del propio modelo COCHE.3ds / RUEDA.3ds (en coordenadas del coche).
// El coche mira hacia +Z (su parte delantera) y su lado izquierdo es +X.
#define COCHE_EJE_DELANTERO_Z    1.316f     // z donde está el eje de las ruedas delanteras
#define COCHE_EJE_TRASERO_Z     -1.017f     // z donde está el eje de las ruedas traseras
#define COCHE_RUEDA_IZQ_X        0.726f     // x de las ruedas del lado izquierdo
#define COCHE_RUEDA_DER_X       -0.709f     // x de las ruedas del lado derecho
#define COCHE_RUEDA_Y            0.171f     // altura del centro de las ruedas
#define COCHE_RADIO_RUEDA        0.371f     // radio de la rueda (para calcular cuánto rueda)
#define COCHE_GIRO_MAX          35.0f       // máximo giro de las ruedas delanteras (grados)

// ---------------------------------------------------------------- Tipos de sombreado
// Cada uno tiene su propio par de shaders (carpeta Shaders/)
#define NUM_SOMBREADOS      3
#define SOMBREADO_PLANO     0   // Un único color por triángulo (se ven las caras)
#define SOMBREADO_GOURAUD   1   // Luz calculada en los vértices y difuminada entre ellos
#define SOMBREADO_PHONG     2   // Luz calculada en cada píxel (el más suave y realista)

// ---------------------------------------------------------------- Cámaras
#define CAMARA_LIBRE        0   // Se mueve con el ratón y los controles de abajo
#define CAMARA_SEGUIMIENTO  1   // Detrás del coche seleccionado
#define CAMARA_AEREA        2   // Encima del coche seleccionado, mirando hacia abajo

// ---------------------------------------------------------------- Proyecciones (12)
#define PROY_PERSP_1PF      0   // Perspectiva frontal (1 punto de fuga)
#define PROY_PERSP_2PF      1   // Perspectiva angular (2 puntos de fuga)
#define PROY_PERSP_3PF      2   // Perspectiva elevada (3 puntos de fuga)
#define PROY_PLANTA         3   // Ortográfica desde arriba
#define PROY_ALZADO         4   // Ortográfica desde delante
#define PROY_PERFIL         5   // Ortográfica desde un lado
#define PROY_ISOMETRICA     6   // Axonométrica: los 3 ejes se acortan igual
#define PROY_DIMETRICA      7   // Axonométrica: 2 ejes se acortan igual
#define PROY_TRIMETRICA     8   // Axonométrica: los 3 ejes se acortan distinto
#define PROY_CABALLERA      9   // Oblicua, profundidad a tamaño real
#define PROY_CABINET        10  // Oblicua, profundidad a la mitad
#define PROY_OBLICUA        11  // Oblicua con ángulo y reducción elegibles

// ---------------------------------------------------------------- Modos de visualización
#define MODO_SOLIDO         0   // Triángulos rellenos
#define MODO_ALAMBRICO      1   // Solo las aristas
#define MODO_PUNTOS         2   // Solo los vértices

// ---------------------------------------------------------------- Materiales
// Índices de la tabla "materiales" (definida en Objects.cpp). Los dos primeros son
// "de color": usan el color propio del objeto (así la carrocería se puede pintar
// del color que se quiera). El resto tienen colores fijos de la tabla de la práctica.
#define MAT_MATE            0
#define MAT_PINTURA         1
#define MAT_ORO             2
#define MAT_PLATA           3
#define MAT_CROMO           4
#define MAT_BRONCE          5
#define MAT_COBRE           6
#define MAT_RUBI            7
#define MAT_ESMERALDA       8
#define MAT_JADE            9
#define MAT_OBSIDIANA       10
#define MAT_PERLA           11
#define MAT_TURQUESA        12
#define MAT_PLASTICO_NEGRO  13
#define MAT_LATON           14
#define NUM_MATERIALES      15

// Un material: cómo responde una superficie a la luz (ver explicación en Objects.cpp)
struct TMaterial {
    const char *nombre;     // Nombre que aparece en la interfaz
    float ambient[3];       // ka: cuánta luz ambiental refleja
    float diffuse[3];       // kd: color "mate" del objeto
    float specular[3];      // ks: color/intensidad del brillo
    float shininess;        // n : concentración del brillo (alto = brillo pequeño y nítido)
    bool  usaColor;         // true: ka y kd se multiplican por el color del objeto
};

extern TMaterial materiales[NUM_MATERIALES];

#define NUM_LUCES           3   // Número de focos de luz puntuales

//************************************************************** Clase TPrimtiva

class TPrimitiva
{
public: // Atributos de la clase
		int ID;				    // Identificador. En los coches es el número que se escribe
		                        // en el stencil para seleccionarlos (coche 1 = 1, coche 2 = 2)
		int tipo;               // Tipo de Objeto (ARCO_ID, COCHE_ID...)
		float tx,ty,tz; 	    // Posición del objeto en el mundo
		float sx,sy,sz; 	    // Escalado del objeto
		float rx,ry,rz;     	// Rotación del objeto (grados)
		float rr;               // COCHE: cuánto han rodado las ruedas sobre su eje (grados)
		float gc;               // COCHE: hacia dónde mira el coche, giro alrededor de Y (grados).
		                        //        0 = mira hacia +Z, 90 = mira hacia +X
		float gr;               // COCHE: giro de las ruedas delanteras respecto al coche
		                        //        (el "volante", en grados; positivo = izquierda)
		float colores[2][4];    // [0] = color principal, [1] = color secundario (RGBA)
		int   material;         // Material del modelo principal (la carrocería en el coche)
		int   material1;        // Material del segundo modelo (las ruedas en el coche)

		float   *modelo0;        // modelo a representar
		int     num_vertices0;   // número de vértices

        float   *modelo1;        // modelo a representar (en el coche: la rueda)
		int     num_vertices1;   // número de vértices

public: // Métodos
 		TPrimitiva(int DL, int tipo);
        void Render(int seleccion, bool reflejo=false);

        // Movimiento del coche
        void Avanzar(float desp);           // Mover desp unidades (positivo adelante, negativo atrás)
        void Girar(float incremento);       // Girar las ruedas delanteras (como el volante)
        glm::mat4 MatrizCoche();            // Matriz Model del coche: Trasladar * Rotar(gc)
};

//************************************************************** Clase TEscena

class TEscena
{
public: // Atributos de la clase
		int   	seleccion;   	// ID del coche seleccionado, 0 = ninguno
        int		num_objects;    // Número de objetos (excepto coches)
        int     num_cars;       // Número de coches

        TPrimitiva  *cars[10];
        TPrimitiva  *objects[100];

        // "Direcciones" (locations) de las variables del programa de shaders que esté
        // activo. Se vuelven a pedir cada vez que se cambia de programa (UsarPrograma).
        int aPositionLocation;
        int aNormalLocation;
        int uProjectionMatrixLocation;
        int uMVMatrixLocation;
		int uColorLocation;
		int uUnlitLocation;
		int uMatAmbientLocation;
		int uMatDiffuseLocation;
		int uMatSpecularLocation;
		int uShininessLocation;
		int uLightPosLocation;
		int uLightIntensityLocation;
		int uAmbientLocation;
		int uAttScaleLocation;

		glm::mat4 projectionMatrix; // Matriz Projection del fotograma actual
        glm::mat4 viewMatrix;       // Matriz View (cámara) del fotograma actual

		Program  *shaderPrograms[NUM_SOMBREADOS];  // Los 3 programas: plano, Gouraud y Phong
		Program  *shaderProgram;                   // El que se está usando ahora

        // Luces (las posiciones están en coordenadas del mundo)
        int     luz_on[NUM_LUCES];          // 1 = encendido, 0 = apagado
        float   luz_intensidad[NUM_LUCES];
        float   luz_posicion[NUM_LUCES][3]; // (x, y, z) de cada foco
        float   luz_ambiente;               // Intensidad de la luz ambiental (0..1)

        float   xy_aspect;                  // Ancho / alto de la zona de dibujo
        int     last_x, last_y;

        // Variables que modifica directamente la interfaz (GLUI)
        int     modo_visual;        // MODO_SOLIDO / MODO_ALAMBRICO / MODO_PUNTOS
        int     z_buffer;           // 1 = prueba de profundidad activada
        int     culling;            // 1 = no dibujar caras traseras
        int     sentido;            // Caras frontales: 0 = antihorario (CCW), 1 = horario (CW)
        int     sombreado;          // SOMBREADO_PLANO / GOURAUD / PHONG
        int     camara;             // CAMARA_LIBRE / SEGUIMIENTO / AEREA
        int     proyeccion;         // Una de las 12 PROY_...
        float   obl_alfa;           // Oblicua general: ángulo con que se dibuja la profundidad
        float   obl_L;              // Oblicua general: reducción de la profundidad
        int     show_ejes;          // Mostrar los ejes globales de referencia
        int     show_focos;         // Mostrar una esfera donde está cada foco

        int     show_car;
        int     show_wheels;
        int     show_road;

        // Cámara libre (las modifican el ratón y los controles del panel inferior)
        GLfloat view_position[3];   // Desplazamiento
        GLfloat view_rotate[16];    // Rotación (matriz 4x4)
        float   scale;              // Zoom (100 = tamaño real)

        float   dist_objetivo;      // Distancia de la cámara al punto que mira (la usan las
                                    // proyecciones paralelas para decidir cuánta escena enseñar)
        float   att_scale;          // Corrige el zoom en la atenuación de las luces

        // Geometría auxiliar creada por código (mismo formato de 8 floats por vértice)
        float   *geo_anillo;   int num_anillo;      // Anillo bajo el coche seleccionado
        float   *geo_flecha;   int num_flecha;      // Flecha sobre el coche seleccionado
        float   *geo_esfera;   int num_esfera;      // Esfera para mostrar los focos
        float   *geo_ejes;     int num_ejes;        // Ejes X, Y, Z
        float   *geo_cubo;     int num_cubo;        // Cubo de referencia

public: // Métodos
		TEscena();

        void InitGL();
		void Render();                  // Dibuja y muestra un fotograma
		void DrawScene();               // Dibuja sin mostrar (se usa también para el picking)
		void RenderCars(bool reflejo=false);
		void RenderObjects(bool reflejo=false);

		void AddCar(TPrimitiva *car);
		void AddObject(TPrimitiva *object);
        void CrearEscenario();

		TPrimitiva *GetCar(int id);
		TPrimitiva *CocheCamara();      // Coche al que siguen las cámaras de seguimiento y aérea

		void Pick3D(int mouse_x, int mouse_y);  // Selección con el ratón (stencil)

		// Shaders, cámara y proyección
		void UsarPrograma(int tipo);    // Activa los shaders del sombreado elegido
		void CalcularVista();           // Calcula la matriz View
		void CalcularProyeccion();      // Calcula la matriz Projection
		glm::mat4 VistaPredefinida();   // Orientación de cada una de las 12 vistas
		void ResetVista();              // Devuelve la cámara libre a su posición inicial

		// Dibujo
		void AplicarMaterial(int material, const float *color);
		void DibujarMalla(float *datos, int num_vertices, const glm::mat4 &model,
		                  const float *color, int material, GLenum modo = GL_TRIANGLES);
		void DibujarAuxiliar(float *datos, int num_vertices, const glm::mat4 &model,
		                     const float *color, GLenum modo = GL_TRIANGLES);
		void DibujarMarcadorSeleccion();
		void DibujarFocos();
		void DibujarEjes();
		void CrearGeometriaAuxiliar();
};

//************************************************************** Clase TGui

class TGui
{
public:
        int             window_id;

        // Variables enlazadas a los controles de GLUI
        int             sel;                // Coche elegido en el radio "Seleccion"
        int             enable_panel2;      // "Permitir Movimiento"
        float           car_color[3];       // Color de la carrocería (R, G, B)
        int             car_material;       // Material de la carrocería

        // Editor del foco elegido (copia de los valores de la escena; al cambiarlos
        // se copian de vuelta en ControlCallback)
        int             foco_sel;           // Foco que se está editando (0, 1 o 2)
        int             foco_on;
        float           foco_intensidad;
        float           foco_posicion[3];

        GLUI            *glui, *glui2;      // Panel derecho y panel inferior
        GLUI_Spinner    *foco_spinner;      // Intensidad del foco (se desactiva si está apagado)
        GLUI_RadioGroup *radio;             // Radio de selección de coche
        GLUI_Panel      *obj_panel;
        GLUI_Panel      *car_panel;
        GLUI_Rotation   *view_rot;          // Bola de rotación del panel inferior
        GLUI_Spinner    *obl_alfa_spinner;  // Ángulo de la oblicua general
        GLUI_Spinner    *obl_L_spinner;     // Reducción de la oblicua general

        // Estado del ratón sobre la escena
        int             boton;          // Botón pulsado (-1 = ninguno)
        int             modificadores;  // Teclas Ctrl / Mayús en el momento de pulsar
        int             down_x, down_y; // Dónde se pulsó
        int             last_x, last_y; // Última posición conocida
        bool            arrastrado;     // true si se ha movido desde que se pulsó (no es un clic)

public:
        TGui();
        void Init(int main_window);
        void ControlCallback(int control);
        void Idle( void );
        void Reshape( int x, int y  );
        void Motion( int x, int y  );
        void Mouse(int button, int button_state, int x, int y );
        void SincronizarSeleccion();     // Hace que la interfaz muestre el coche seleccionado
        void SincronizarFoco();          // Hace que el editor muestre el foco elegido
};

//************************************************************** Variables de clase

extern TEscena  escena;
extern TGui     gui;

#endif
