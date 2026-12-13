
/****************************************************************************************

    CarGL (Objects.cpp)

    Grado en Ingenier�a Multimedia.
    Pr�ctica de Gr�ficos por Computador.
    OpenGL con Shaders.
  ---------------------------------------------------------------------------------------

    2012 - 2022 (C) Juan Antonio Puchol Garc�a (puchol@dccia.ua.es)


*****************************************************************************************/

#include "Objects.h"
#include <GL/glui.h>

#include "load3ds.c"

// Variable para inicializar los vectores correpondientes con los valores iniciales
GLfloat light0_ambient_c[4]  = {   0.2f,   0.2f,  0.2f, 1.0f };
GLfloat light0_diffuse_c[4]  = {   0.8f,   0.8f,  0.8f, 1.0f };
GLfloat light0_specular_c[4] = {   1.0f,   1.0f,  1.0f, 1.0f };
GLfloat light0_position_c[4] = {-100.0f, 100.0f, 50.0f, 1.0f };

GLfloat light1_ambient_c[4]  = {   0.2f,   0.2f,  0.2f, 1.0f };
GLfloat light1_diffuse_c[4]  = {   0.8f,   0.8f,  0.8f, 1.0f };
GLfloat light1_specular_c[4] = {   1.0f,   1.0f,  1.0f, 1.0f };
GLfloat light1_position_c[4] = {   0.0f, 100.0f,  0.0f, 1.0f };

GLfloat mat_ambient_c[4]    = { 0.7f, 0.7f, 0.7f, 1.0f };
GLfloat mat_diffuse_c[4]    = { 0.8f, 0.8f, 0.8f, 1.0f };
GLfloat mat_specular_c[4]   = { 1.0f, 1.0f, 1.0f, 1.0f };
GLfloat mat_shininess_c[1] = { 100.0f };

// Matriz de 4x4 = (I)
float view_rotate_c[16] = { 1,0,0,0, 0,1,0,0, 0,0,1,0, 0,0,0,1 };
float view_position_c[3] = { 0.0, -2.0, -9.0 };

float coloresc_c[2][4] = { {0.8, 0.5, 0.0, 1.0}, {0.5, 0.5, 0.5, 1.0}}; // Color del coche
float coloresr_c[2][4] = { {0.3, 0.3, 0.3, 1.0}, {1.0, 1.0, 1.0, 1.0}}; // Color de la carretera

//************************************************************** Variables de clase

TEscena escena;
TGui    gui;

//************************************************************** Clase TPrimitiva

TPrimitiva::TPrimitiva(int DL, int t)
{

    ID   = DL;
    tipo = t;

    sx = sy = sz = 1;
    rx = ry = rz = 0;
	switch (tipo) {
		case ARCO_ID: {  // Creación del arco
		    tx = ty = tz = 0;

            memcpy(colores, coloresr_c, 8*sizeof(float));

            colores[0][0] = 0.85;   // Piedra
            colores[0][1] = 0.80;
            colores[0][2] = 0.70;

            modelo0 = Load3DS("../../Modelos/ARCO.3ds", &num_vertices0);
            modelo1 = NULL;
            break;
		}
		case BANCO_ID: {  // Creación del banco
		    tx = ty = tz = 0;

            memcpy(colores, coloresr_c, 8*sizeof(float));

            colores[0][0] = 0.55;   // Madera
            colores[0][1] = 0.35;
            colores[0][2] = 0.20;

            modelo0 = Load3DS("../../Modelos/BANCO.3ds", &num_vertices0);
            modelo1 = NULL;
            break;
		}
		case CALLE_ID: {  // Creación de la calle
		    tx = ty = tz = 0;

            memcpy(colores, coloresr_c, 8*sizeof(float));

            colores[0][0] = 0.40;   // Asfalto
            colores[0][1] = 0.40;
            colores[0][2] = 0.42;

            modelo0 = Load3DS("../../Modelos/CALLE.3ds", &num_vertices0);
            modelo1 = NULL;
            break;
		}
		case CASA1_ID: {  // Creación de la casa 1
		    tx = ty = tz = 0;

            memcpy(colores, coloresr_c, 8*sizeof(float));

            colores[0][0] = 0.85;   // Teja / ladrillo
            colores[0][1] = 0.55;
            colores[0][2] = 0.40;

            modelo0 = Load3DS("../../Modelos/CASA1.3ds", &num_vertices0);
            modelo1 = NULL;
            break;
		}
		case CASA2_ID: {  // Creación de la casa 2
		    tx = ty = tz = 0;

            memcpy(colores, coloresr_c, 8*sizeof(float));

            colores[0][0] = 0.95;   // Amarillo claro
            colores[0][1] = 0.85;
            colores[0][2] = 0.60;

            modelo0 = Load3DS("../../Modelos/CASA2.3ds", &num_vertices0);
            modelo1 = NULL;
            break;
		}
		case FAROLA_ID: {  // Creación de la farola
		    tx = ty = tz = 0;

            memcpy(colores, coloresr_c, 8*sizeof(float));

            colores[0][0] = 0.15;   // Metal oscuro
            colores[0][1] = 0.15;
            colores[0][2] = 0.18;

            modelo0 = Load3DS("../../Modelos/FAROLA.3ds", &num_vertices0);
            modelo1 = NULL;
            break;
		}
		case MESA_ID: {  // Creación de la mesa
		    tx = ty = tz = 0;

            memcpy(colores, coloresr_c, 8*sizeof(float));

            colores[0][0] = 0.65;   // Madera clara
            colores[0][1] = 0.45;
            colores[0][2] = 0.25;

            modelo0 = Load3DS("../../Modelos/MESA.3ds", &num_vertices0);
            modelo1 = NULL;
            break;
		}
		case PLAZA_ID: {  // Creación de la plaza
		    tx = ty = tz = 0;

            memcpy(colores, coloresr_c, 8*sizeof(float));

            colores[0][0] = 0.90;   // Piedra blanca
            colores[0][1] = 0.90;
            colores[0][2] = 0.85;

            modelo0 = Load3DS("../../Modelos/PLAZA.3ds", &num_vertices0);
            modelo1 = NULL;
            break;
		}
		case RUEDA_ID: {  // Creación de la rueda
		    tx = ty = tz = 0;

            memcpy(colores, coloresr_c, 8*sizeof(float));

            colores[0][0] = 0.10;   // Neumático
            colores[0][1] = 0.10;
            colores[0][2] = 0.10;

            modelo0 = Load3DS("../../Modelos/RUEDA.3ds", &num_vertices0);
            modelo1 = NULL;
            break;
		}
		case TEATRO_ID: {  // Creación del teatro
		    tx = ty = tz = 0;

            memcpy(colores, coloresr_c, 8*sizeof(float));

            colores[0][0] = 0.70;   // Rojo
            colores[0][1] = 0.20;
            colores[0][2] = 0.20;

            modelo0 = Load3DS("../../Modelos/TEATRO.3ds", &num_vertices0);
            modelo1 = NULL;
            break;
		}
		case VAYA_ID: {  // Creación de la vaya
		    tx = ty = tz = 0;

            memcpy(colores, coloresr_c, 8*sizeof(float));

            colores[0][0] = 0.20;   // Verde
            colores[0][1] = 0.50;
            colores[0][2] = 0.20;

            modelo0 = Load3DS("../../Modelos/VAYA.3ds", &num_vertices0);
            modelo1 = NULL;
            break;
		}
		case TEMPLO_ID: {  // Creación del templo
		    tx = ty = tz = 0;

            memcpy(colores, coloresr_c, 8*sizeof(float));

            colores[0][0] = 0.95;   // Mármol
            colores[0][1] = 0.95;
            colores[0][2] = 0.90;

            modelo0 = Load3DS("../../Modelos/TEMPLO.3ds", &num_vertices0);
            modelo1 = NULL;
            break;
		}
		case COCHE_ID: { // Creaci�n del coche

		    tx = -2.0;
		    ty =  0.0;
		    tz =  0.0;
		    rr =  0.0;

		    memcpy(colores, coloresc_c, 8*sizeof(float));

            //************************ Cargar modelos 3ds ***********************************
            // formato 8 floats por v�rtice (x, y, z, A, B, C, u, v)
            modelo0 = Load3DS("../../Modelos/COCHE.3ds", &num_vertices0);
            modelo1 = Load3DS("../../Modelos/RUEDA.3ds", &num_vertices1);
            break;
		}
	} // switch
}

void __fastcall TPrimitiva::Render(int seleccion, bool reflejo)
{
    glm::mat4   modelMatrix;
    glm::mat4   modelViewMatrix;
    switch (tipo) {

        case ARCO_ID: {
            if (escena.show_road) {
                // Cálculo de la ModelView
                modelMatrix     = glm::mat4(1.0f); // matriz identidad

                modelMatrix     = glm::translate(modelMatrix, glm::vec3(tx, ty, tz));
                modelMatrix     = glm::rotate(modelMatrix, (float) glm::radians(ry), glm::vec3(0,1,0)); // rotación alrededor del eje y en radianes
                modelMatrix     = glm::scale(modelMatrix, glm::vec3(sx, sy, sz));

                modelViewMatrix = escena.viewMatrix * modelMatrix;
                // Envía nuestra ModelView al Vertex Shader
                glUniformMatrix4fv(escena.uMVMatrixLocation, 1, GL_FALSE, &modelViewMatrix[0][0]);

                // Pintar el arco
                glUniform4fv(escena.uColorLocation, 1, colores[0]);
                //                   Asociamos los vértices y sus normales
                glVertexAttribPointer(escena.aPositionLocation, POSITION_COMPONENT_COUNT, GL_FLOAT, false, STRIDE, modelo0);
                glVertexAttribPointer(escena.aNormalLocation, NORMAL_COMPONENT_COUNT, GL_FLOAT, false, STRIDE, modelo0+3);

                glDrawArrays(GL_TRIANGLES, 0, num_vertices0);
            }
            break;
        } // case ARCO_ID:
        case BANCO_ID: {
            if (escena.show_road) {
                // Cálculo de la ModelView
                modelMatrix     = glm::mat4(1.0f); // matriz identidad

                modelMatrix     = glm::translate(modelMatrix, glm::vec3(tx, ty, tz));
                modelMatrix     = glm::rotate(modelMatrix, (float) glm::radians(ry), glm::vec3(0,1,0)); // rotación alrededor del eje y en radianes
                modelMatrix     = glm::scale(modelMatrix, glm::vec3(sx, sy, sz));

                modelViewMatrix = escena.viewMatrix * modelMatrix;
                // Envía nuestra ModelView al Vertex Shader
                glUniformMatrix4fv(escena.uMVMatrixLocation, 1, GL_FALSE, &modelViewMatrix[0][0]);

                // Pintar el banco
                glUniform4fv(escena.uColorLocation, 1, colores[0]);
                //                   Asociamos los vértices y sus normales
                glVertexAttribPointer(escena.aPositionLocation, POSITION_COMPONENT_COUNT, GL_FLOAT, false, STRIDE, modelo0);
                glVertexAttribPointer(escena.aNormalLocation, NORMAL_COMPONENT_COUNT, GL_FLOAT, false, STRIDE, modelo0+3);

                glDrawArrays(GL_TRIANGLES, 0, num_vertices0);
            }
            break;
        } // case BANCO_ID:
        case CALLE_ID: {
            if (escena.show_road) {
                // Cálculo de la ModelView
                modelMatrix     = glm::mat4(1.0f); // matriz identidad

                modelMatrix     = glm::translate(modelMatrix, glm::vec3(tx, ty, tz));
                modelMatrix     = glm::rotate(modelMatrix, (float) glm::radians(ry), glm::vec3(0,1,0)); // rotación alrededor del eje y en radianes
                modelMatrix     = glm::scale(modelMatrix, glm::vec3(sx, sy, sz));

                modelViewMatrix = escena.viewMatrix * modelMatrix;
                // Envía nuestra ModelView al Vertex Shader
                glUniformMatrix4fv(escena.uMVMatrixLocation, 1, GL_FALSE, &modelViewMatrix[0][0]);

                // Pintar la calle
                glUniform4fv(escena.uColorLocation, 1, colores[0]);
                //                   Asociamos los vértices y sus normales
                glVertexAttribPointer(escena.aPositionLocation, POSITION_COMPONENT_COUNT, GL_FLOAT, false, STRIDE, modelo0);
                glVertexAttribPointer(escena.aNormalLocation, NORMAL_COMPONENT_COUNT, GL_FLOAT, false, STRIDE, modelo0+3);

                glDrawArrays(GL_TRIANGLES, 0, num_vertices0);
            }
            break;
        } // case CALLE_ID:
        case CASA1_ID: {
            if (escena.show_road) {
                // Cálculo de la ModelView
                modelMatrix     = glm::mat4(1.0f); // matriz identidad

                modelMatrix     = glm::translate(modelMatrix, glm::vec3(tx, ty, tz));
                modelMatrix     = glm::rotate(modelMatrix, (float) glm::radians(ry), glm::vec3(0,1,0)); // rotación alrededor del eje y en radianes
                modelMatrix     = glm::scale(modelMatrix, glm::vec3(sx, sy, sz));

                modelViewMatrix = escena.viewMatrix * modelMatrix;
                // Envía nuestra ModelView al Vertex Shader
                glUniformMatrix4fv(escena.uMVMatrixLocation, 1, GL_FALSE, &modelViewMatrix[0][0]);

                // Pintar la casa 1
                glUniform4fv(escena.uColorLocation, 1, colores[0]);
                //                   Asociamos los vértices y sus normales
                glVertexAttribPointer(escena.aPositionLocation, POSITION_COMPONENT_COUNT, GL_FLOAT, false, STRIDE, modelo0);
                glVertexAttribPointer(escena.aNormalLocation, NORMAL_COMPONENT_COUNT, GL_FLOAT, false, STRIDE, modelo0+3);

                glDrawArrays(GL_TRIANGLES, 0, num_vertices0);
            }
            break;
        } // case CASA1_ID:
        case CASA2_ID: {
            if (escena.show_road) {
                // Cálculo de la ModelView
                modelMatrix     = glm::mat4(1.0f); // matriz identidad

                modelMatrix     = glm::translate(modelMatrix, glm::vec3(tx, ty, tz));
                modelMatrix     = glm::rotate(modelMatrix, (float) glm::radians(ry), glm::vec3(0,1,0)); // rotación alrededor del eje y en radianes
                modelMatrix     = glm::scale(modelMatrix, glm::vec3(sx, sy, sz));

                modelViewMatrix = escena.viewMatrix * modelMatrix;
                // Envía nuestra ModelView al Vertex Shader
                glUniformMatrix4fv(escena.uMVMatrixLocation, 1, GL_FALSE, &modelViewMatrix[0][0]);

                // Pintar la casa 2
                glUniform4fv(escena.uColorLocation, 1, colores[0]);
                //                   Asociamos los vértices y sus normales
                glVertexAttribPointer(escena.aPositionLocation, POSITION_COMPONENT_COUNT, GL_FLOAT, false, STRIDE, modelo0);
                glVertexAttribPointer(escena.aNormalLocation, NORMAL_COMPONENT_COUNT, GL_FLOAT, false, STRIDE, modelo0+3);

                glDrawArrays(GL_TRIANGLES, 0, num_vertices0);
            }
            break;
        } // case CASA2_ID:
        case FAROLA_ID: {
            if (escena.show_road) {
                // Cálculo de la ModelView
                modelMatrix     = glm::mat4(1.0f); // matriz identidad

                modelMatrix     = glm::translate(modelMatrix, glm::vec3(tx, ty, tz));
                modelMatrix     = glm::rotate(modelMatrix, (float) glm::radians(ry), glm::vec3(0,1,0)); // rotación alrededor del eje y en radianes
                modelMatrix     = glm::scale(modelMatrix, glm::vec3(sx, sy, sz));

                modelViewMatrix = escena.viewMatrix * modelMatrix;
                // Envía nuestra ModelView al Vertex Shader
                glUniformMatrix4fv(escena.uMVMatrixLocation, 1, GL_FALSE, &modelViewMatrix[0][0]);

                // Pintar la farola
                glUniform4fv(escena.uColorLocation, 1, colores[0]);
                //                   Asociamos los vértices y sus normales
                glVertexAttribPointer(escena.aPositionLocation, POSITION_COMPONENT_COUNT, GL_FLOAT, false, STRIDE, modelo0);
                glVertexAttribPointer(escena.aNormalLocation, NORMAL_COMPONENT_COUNT, GL_FLOAT, false, STRIDE, modelo0+3);

                glDrawArrays(GL_TRIANGLES, 0, num_vertices0);
            }
            break;
        } // case FAROLA_ID:
        case MESA_ID: {
            if (escena.show_road) {
                // Cálculo de la ModelView
                modelMatrix     = glm::mat4(1.0f); // matriz identidad

                modelMatrix     = glm::translate(modelMatrix, glm::vec3(tx, ty, tz));
                modelMatrix     = glm::rotate(modelMatrix, (float) glm::radians(ry), glm::vec3(0,1,0)); // rotación alrededor del eje y en radianes
                modelMatrix     = glm::scale(modelMatrix, glm::vec3(sx, sy, sz));

                modelViewMatrix = escena.viewMatrix * modelMatrix;
                // Envía nuestra ModelView al Vertex Shader
                glUniformMatrix4fv(escena.uMVMatrixLocation, 1, GL_FALSE, &modelViewMatrix[0][0]);

                // Pintar la mesa
                glUniform4fv(escena.uColorLocation, 1, colores[0]);
                //                   Asociamos los vértices y sus normales
                glVertexAttribPointer(escena.aPositionLocation, POSITION_COMPONENT_COUNT, GL_FLOAT, false, STRIDE, modelo0);
                glVertexAttribPointer(escena.aNormalLocation, NORMAL_COMPONENT_COUNT, GL_FLOAT, false, STRIDE, modelo0+3);

                glDrawArrays(GL_TRIANGLES, 0, num_vertices0);
            }
            break;
        } // case MESA_ID:
        case PLAZA_ID: {
            if (escena.show_road) {
                // Cálculo de la ModelView
                modelMatrix     = glm::mat4(1.0f); // matriz identidad

                modelMatrix     = glm::translate(modelMatrix, glm::vec3(tx, ty, tz));
                modelMatrix     = glm::rotate(modelMatrix, (float) glm::radians(ry), glm::vec3(0,1,0)); // rotación alrededor del eje y en radianes
                modelMatrix     = glm::scale(modelMatrix, glm::vec3(sx, sy, sz));

                modelViewMatrix = escena.viewMatrix * modelMatrix;
                // Envía nuestra ModelView al Vertex Shader
                glUniformMatrix4fv(escena.uMVMatrixLocation, 1, GL_FALSE, &modelViewMatrix[0][0]);

                // Pintar la plaza
                glUniform4fv(escena.uColorLocation, 1, colores[0]);
                //                   Asociamos los vértices y sus normales
                glVertexAttribPointer(escena.aPositionLocation, POSITION_COMPONENT_COUNT, GL_FLOAT, false, STRIDE, modelo0);
                glVertexAttribPointer(escena.aNormalLocation, NORMAL_COMPONENT_COUNT, GL_FLOAT, false, STRIDE, modelo0+3);

                glDrawArrays(GL_TRIANGLES, 0, num_vertices0);
            }
            break;
        } // case PLAZA_ID:
        case RUEDA_ID: {
            if (escena.show_road) {
                // Cálculo de la ModelView
                modelMatrix     = glm::mat4(1.0f); // matriz identidad

                modelMatrix     = glm::translate(modelMatrix, glm::vec3(tx, ty, tz));
                modelMatrix     = glm::rotate(modelMatrix, (float) glm::radians(ry), glm::vec3(0,1,0)); // rotación alrededor del eje y en radianes
                modelMatrix     = glm::scale(modelMatrix, glm::vec3(sx, sy, sz));

                modelViewMatrix = escena.viewMatrix * modelMatrix;
                // Envía nuestra ModelView al Vertex Shader
                glUniformMatrix4fv(escena.uMVMatrixLocation, 1, GL_FALSE, &modelViewMatrix[0][0]);

                // Pintar la rueda
                glUniform4fv(escena.uColorLocation, 1, colores[0]);
                //                   Asociamos los vértices y sus normales
                glVertexAttribPointer(escena.aPositionLocation, POSITION_COMPONENT_COUNT, GL_FLOAT, false, STRIDE, modelo0);
                glVertexAttribPointer(escena.aNormalLocation, NORMAL_COMPONENT_COUNT, GL_FLOAT, false, STRIDE, modelo0+3);

                glDrawArrays(GL_TRIANGLES, 0, num_vertices0);
            }
            break;
        } // case RUEDA_ID:
        case TEATRO_ID: {
            if (escena.show_road) {
                // Cálculo de la ModelView
                modelMatrix     = glm::mat4(1.0f); // matriz identidad

                modelMatrix     = glm::translate(modelMatrix, glm::vec3(tx, ty, tz));
                modelMatrix     = glm::rotate(modelMatrix, (float) glm::radians(ry), glm::vec3(0,1,0)); // rotación alrededor del eje y en radianes
                modelMatrix     = glm::scale(modelMatrix, glm::vec3(sx, sy, sz));

                modelViewMatrix = escena.viewMatrix * modelMatrix;
                // Envía nuestra ModelView al Vertex Shader
                glUniformMatrix4fv(escena.uMVMatrixLocation, 1, GL_FALSE, &modelViewMatrix[0][0]);

                // Pintar el teatro
                glUniform4fv(escena.uColorLocation, 1, colores[0]);
                //                   Asociamos los vértices y sus normales
                glVertexAttribPointer(escena.aPositionLocation, POSITION_COMPONENT_COUNT, GL_FLOAT, false, STRIDE, modelo0);
                glVertexAttribPointer(escena.aNormalLocation, NORMAL_COMPONENT_COUNT, GL_FLOAT, false, STRIDE, modelo0+3);

                glDrawArrays(GL_TRIANGLES, 0, num_vertices0);
            }
            break;
        } // case TEATRO_ID:
        case VAYA_ID: {
            if (escena.show_road) {
                // Cálculo de la ModelView
                modelMatrix     = glm::mat4(1.0f); // matriz identidad

                modelMatrix     = glm::translate(modelMatrix, glm::vec3(tx, ty, tz));
                modelMatrix     = glm::rotate(modelMatrix, (float) glm::radians(ry), glm::vec3(0,1,0)); // rotación alrededor del eje y en radianes
                modelMatrix     = glm::scale(modelMatrix, glm::vec3(sx, sy, sz));

                modelViewMatrix = escena.viewMatrix * modelMatrix;
                // Envía nuestra ModelView al Vertex Shader
                glUniformMatrix4fv(escena.uMVMatrixLocation, 1, GL_FALSE, &modelViewMatrix[0][0]);

                // Pintar la vaya
                glUniform4fv(escena.uColorLocation, 1, colores[0]);
                //                   Asociamos los vértices y sus normales
                glVertexAttribPointer(escena.aPositionLocation, POSITION_COMPONENT_COUNT, GL_FLOAT, false, STRIDE, modelo0);
                glVertexAttribPointer(escena.aNormalLocation, NORMAL_COMPONENT_COUNT, GL_FLOAT, false, STRIDE, modelo0+3);

                glDrawArrays(GL_TRIANGLES, 0, num_vertices0);
            }
            break;
        } // case VAYA_ID:
        case TEMPLO_ID: {
            if (escena.show_road) {
                // Cálculo de la ModelView
                modelMatrix     = glm::mat4(1.0f); // matriz identidad

                modelMatrix     = glm::translate(modelMatrix, glm::vec3(tx, ty, tz));
                modelMatrix     = glm::rotate(modelMatrix, (float) glm::radians(ry), glm::vec3(0,1,0)); // rotación alrededor del eje y en radianes
                modelMatrix     = glm::scale(modelMatrix, glm::vec3(sx, sy, sz));

                modelViewMatrix = escena.viewMatrix * modelMatrix;
                // Envía nuestra ModelView al Vertex Shader
                glUniformMatrix4fv(escena.uMVMatrixLocation, 1, GL_FALSE, &modelViewMatrix[0][0]);

                // Pintar el templo
                glUniform4fv(escena.uColorLocation, 1, colores[0]);
                //                   Asociamos los vértices y sus normales
                glVertexAttribPointer(escena.aPositionLocation, POSITION_COMPONENT_COUNT, GL_FLOAT, false, STRIDE, modelo0);
                glVertexAttribPointer(escena.aNormalLocation, NORMAL_COMPONENT_COUNT, GL_FLOAT, false, STRIDE, modelo0+3);

                glDrawArrays(GL_TRIANGLES, 0, num_vertices0);
            }
            break;
        } // case TEMPLO_ID:
        case COCHE_ID: {
            if (escena.show_car) {
                glUniform4fv(escena.uColorLocation, 1, (const GLfloat *) colores[0]);
                // Asociamos los v�rtices y sus normales
                glVertexAttribPointer(escena.aPositionLocation, POSITION_COMPONENT_COUNT, GL_FLOAT, false, STRIDE, modelo0);
                glVertexAttribPointer(escena.aNormalLocation, NORMAL_COMPONENT_COUNT, GL_FLOAT, false, STRIDE, modelo0+3);

                // C�lculo de la matriz modelo
                modelMatrix     = glm::mat4(1.0f); // matriz identidad
                modelMatrix     = glm::translate(modelMatrix,glm::vec3(tx, ty, tz));

                modelViewMatrix = escena.viewMatrix * modelMatrix;

                // Env�a nuestra ModelView al Vertex Shader
                glUniformMatrix4fv(escena.uMVMatrixLocation, 1, GL_FALSE, &modelViewMatrix[0][0]);

                glDrawArrays(GL_TRIANGLES, 0, num_vertices0);
            }


            if (escena.show_wheels)
            {
                glUniform4fv(escena.uColorLocation, 1, (const GLfloat *) colores[1]);
                // Asociamos los v�rtices y sus normales
                glVertexAttribPointer(escena.aPositionLocation, POSITION_COMPONENT_COUNT, GL_FLOAT, false, STRIDE, modelo1);
                glVertexAttribPointer(escena.aNormalLocation, NORMAL_COMPONENT_COUNT, GL_FLOAT, false, STRIDE, modelo1+3);

                // RUEDA Delantera Izquierda : C�lculo de la matriz modelo
                modelMatrix     = glm::mat4(1.0f); // matriz identidad

                modelMatrix     = glm::translate(modelMatrix, glm::vec3(tx-0.709, ty+0.171, tz+1.316));
                modelMatrix     = glm::rotate(modelMatrix, (float) glm::radians(rr), glm::vec3(1,0,0));      // en radianes
                modelMatrix     = glm::rotate(modelMatrix, (float) glm::radians(180.0), glm::vec3(0,0,1));   // en radianes

                modelViewMatrix = escena.viewMatrix * modelMatrix;

                // Envia nuestra ModelView al Vertex Shader
                glUniformMatrix4fv(escena.uMVMatrixLocation, 1, GL_FALSE, &modelViewMatrix[0][0]);

                glDrawArrays(GL_TRIANGLES, 0, num_vertices1);

                // RUEDA Trasera Derecha : C�lculo de la matriz modelo
                modelMatrix     = glm::mat4(1.0f); // matriz identidad
                modelMatrix     = glm::translate(modelMatrix, glm::vec3(tx+0.726, ty+0.171, tz+1.316));
                modelMatrix     = glm::rotate(modelMatrix, (float) glm::radians(rr), glm::vec3(1,0,0));

                modelViewMatrix = escena.viewMatrix * modelMatrix;

                // Envia nuestra ModelView al Vertex Shader
                glUniformMatrix4fv(escena.uMVMatrixLocation, 1, GL_FALSE, &modelViewMatrix[0][0]);

                glDrawArrays(GL_TRIANGLES, 0, num_vertices1);

                // RUEDA Delantera Izquierda : C�lculo de la matriz modelo
                modelMatrix     = glm::mat4(1.0f); // matriz identidad

                modelMatrix     = glm::translate(modelMatrix, glm::vec3(tx-0.709, ty+0.171, tz-1.017));
                modelMatrix     = glm::rotate(modelMatrix, (float) glm::radians(rr), glm::vec3(1,0,0));      // en radianes
                modelMatrix     = glm::rotate(modelMatrix, (float) glm::radians(180.0), glm::vec3(0,0,1));   // en radianes

                modelViewMatrix = escena.viewMatrix * modelMatrix;

                // Envia nuestra ModelView al Vertex Shader
                glUniformMatrix4fv(escena.uMVMatrixLocation, 1, GL_FALSE, &modelViewMatrix[0][0]);

                glDrawArrays(GL_TRIANGLES, 0, num_vertices1);

                // RUEDA Trasera Derecha : C�lculo de la matriz modelo
                modelMatrix     = glm::mat4(1.0f); // matriz identidad
                modelMatrix     = glm::translate(modelMatrix, glm::vec3(tx+0.726, ty+0.171, tz-1.017));
                modelMatrix     = glm::rotate(modelMatrix, (float) glm::radians(rr), glm::vec3(1,0,0));

                modelViewMatrix = escena.viewMatrix * modelMatrix;

                // Envia nuestra ModelView al Vertex Shader
                glUniformMatrix4fv(escena.uMVMatrixLocation, 1, GL_FALSE, &modelViewMatrix[0][0]);

                glDrawArrays(GL_TRIANGLES, 0, num_vertices1);

            }
            break;
        } // case COCHE_ID:
    } // switch

}

//************************************************************** Clase TEscena

TEscena::TEscena() {

    seleccion = 1;
    num_objects = 0;
    num_cars = 0;

    show_car = 1;
    show_wheels = 1;
    show_road = 1;

    // live variables usadas por GLUI en TGui
    wireframe = 0;
    z_buffer = 1;
    culling = 0;

    scale = 100.0;
    xy_aspect = 1;
    last_x = 0;
    last_y = 0;

    memcpy(view_position, view_position_c, 3*sizeof(float));
    memcpy(view_rotate, view_rotate_c, 16*sizeof(float));

    memcpy(light0_ambient, light0_ambient_c, 4*sizeof(float));

    memcpy(light0_ambient, light0_ambient_c, 4*sizeof(float));
    memcpy(light0_diffuse, light0_diffuse_c, 4*sizeof(float));
    memcpy(light0_specular, light0_specular_c, 4*sizeof(float));
    memcpy(light0_position, light0_position_c, 4*sizeof(float));

    memcpy(light1_ambient, light1_ambient_c, 4*sizeof(float));
    memcpy(light1_diffuse, light1_diffuse_c, 4*sizeof(float));
    memcpy(light1_specular, light1_specular_c, 4*sizeof(float));
    memcpy(light1_position, light1_position_c, 4*sizeof(float));

    memcpy(mat_ambient, mat_ambient_c, 4*sizeof(float));
    memcpy(mat_diffuse, mat_diffuse_c, 4*sizeof(float));
    memcpy(mat_specular, mat_specular_c, 4*sizeof(float));
    memcpy(mat_shininess, mat_shininess_c, 1*sizeof(float));
}

void __fastcall TEscena::InitGL()
{
    int tx, ty, tw, th;

    // Habilita el z_buffer
    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LESS);

    // Inicializaci�n de GLEW
    std::cout << "Inicializando GLEW" << std::endl << std::endl;
    if(glewInit() != GLEW_OK)
        throw std::runtime_error("glewInit failed");

    // print out some info about the graphics drivers
    std::cout << "OpenGL version: " << glGetString(GL_VERSION) << std::endl;
    std::cout << "GLSL version: " << glGetString(GL_SHADING_LANGUAGE_VERSION) << std::endl;
    std::cout << "Vendedor: " << glGetString(GL_VENDOR) << std::endl;
    std::cout << "Renderer: " << glGetString(GL_RENDERER) << std::endl;

    // Carga de los Shaders
    std::cout << std::endl << "Cargando Shaders" << std::endl;

    Shader shader;

    std::vector<GLuint> shaders;
    shaders.push_back(shader.LoadShader("../../Shaders/VertexShader.glsl", GL_VERTEX_SHADER));
    //std::cout << "Vertex Shader: " << shader.ReturnShaderID() << std::endl;
    shaders.push_back(shader.LoadShader("../../Shaders/FragmentShader.glsl", GL_FRAGMENT_SHADER));
    //std::cout << "Fragment Shader: " << shader.ReturnShaderID() << std::endl;
    shaderProgram = new Program(shaders);

    //std::cout << "Shader Program: " << shaderProgram->ReturnProgramID() << std::endl;

    glUseProgram(shaderProgram->ReturnProgramID());
    //glValidateProgram(shaderProgram->ReturnProgramID());

    aPositionLocation=shaderProgram->attrib(A_POSITION);
    aNormalLocation=shaderProgram->attrib(A_NORMAL);

    uProjectionMatrixLocation=shaderProgram->uniform(U_PROJECTIONMATRIX);
    uMVMatrixLocation=shaderProgram->uniform(U_MVMATRIX);
    uVMatrixLocation=shaderProgram->uniform(U_VMATRIX);
    uColorLocation=shaderProgram->uniform(U_COLOR);
    uLuz0Location=shaderProgram->uniform(U_LUZ0);

    /*
    std::cout << "a_Position Location: " << aPositionLocation << std::endl;
    std::cout << "a_Normal Location: " << aNormalLocation << std::endl;

    std::cout << "u_ProjectionMatrix Location: " << uProjectionMatrixLocation << std::endl;
    std::cout << "u_MVMatrix Location: " << uMVMatrixLocation << std::endl;
    std::cout << "u_VMatrix Location: " << uVMatrixLocation << std::endl;
    std::cout << "u_Color Location: " << uColorLocation << std::endl;
    std::cout << "u_Luz0 Location: " << uLuz0Location << std::endl;
    */

    // Habilitamos el paso de attributes
    glEnableVertexAttribArray(aPositionLocation);
    glEnableVertexAttribArray(aNormalLocation);

    // Estableciendo la matriz de proyecci�n perspectiva
    GLUI_Master.get_viewport_area( &tx, &ty, &tw, &th );
    xy_aspect = (float)tw / (float)th;
    projectionMatrix = glm::perspective(45.0f, xy_aspect, 0.1f, 1000.0f);
    glUniformMatrix4fv(uProjectionMatrixLocation, 1, GL_FALSE, glm::value_ptr(projectionMatrix));
}


/************************** TEscena::AddCar(TPrimitiva *car) *****************/

void __fastcall TEscena::AddCar(TPrimitiva *car)
{
    cars[num_cars] = car;
    num_cars++;
}

/******************** TEscena::AddObject(TPrimitiva *object) *****************/

void __fastcall TEscena::AddObject(TPrimitiva *object)
{
    objects[num_objects] = object;
    num_objects++;
}

/******************** TPrimitiva *TEscena::GetCar(int id) ********************/

TPrimitiva __fastcall *TEscena::GetCar(int id)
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

void __fastcall TEscena::RenderCars(bool reflejo) {

    for (int i=0; i<num_cars; i++)
    {
        cars[i]->Render(seleccion, reflejo);
    }
}

/******************** TEscena::RenderCars() **********************************/

void __fastcall TEscena::RenderObjects(bool reflejo) {

    for (int i=0; i<num_objects; i++)
    {
        objects[i]->Render(seleccion, reflejo);
    }
}

/***************************************** TEscena::Render() *****************/

void __fastcall TEscena::Render()
{
    glm::mat4 rotateMatrix;

    glClearColor(0.0, 0.7, 0.9, 1.0);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    //glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);

    // C�lculo de la vista (c�mara)
    viewMatrix      = glm::mat4(1.0f);
    rotateMatrix    = glm::make_mat4(view_rotate);
    viewMatrix      = glm::translate(viewMatrix,glm::vec3(view_position[0], view_position[1], view_position[2]));
    viewMatrix      = viewMatrix*rotateMatrix;
    viewMatrix      = glm::scale(viewMatrix,glm::vec3(scale/100.0, scale/100.0, scale/100.0));

    glUniform1i(uLuz0Location, gui.light0_enabled);
    glUniformMatrix4fv(uVMatrixLocation, 1, GL_FALSE, glm::value_ptr(viewMatrix)); // Para la luz matrix view pero sin escalado!

    // Dibujar carretera y objetos
    RenderObjects(seleccion);

    // Dibujar coches
    RenderCars(seleccion);

    glutSwapBuffers();
}

// Selecciona un objeto a trav�s del rat�n
void __fastcall TEscena::Pick3D(int mouse_x, int mouse_y)
{
}

// Crea todo el escenario
void __fastcall TEscena::CrearEscenario()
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
}

//************************************************************** Clase TGui

TGui::TGui()
{
    sel = 1;
    enable_panel2 = 1;
    light0_enabled = 1;
    light1_enabled = 1;
    light0_intensity = 0.8;
    light1_intensity = 0.8;
    memcpy(light0_position, light0_position_c, 4*sizeof(float));
    memcpy(light1_position, light1_position_c, 4*sizeof(float));
}

void controlCallback(int control)
{
    gui.ControlCallback(control);
}

void __fastcall TGui::Init(int main_window) {

    /****************************************************/
    /*        C�digo con el interfaz Gr�fico GLUI       */
    /****************************************************/
    printf( "GLUI version: %3.2f\n", GLUI_Master.get_version() );

    window_id = main_window;

    /*** Crea a ventana lateral ***/
    glui = GLUI_Master.create_glui_subwindow( window_id, GLUI_SUBWINDOW_RIGHT );

    // A�ade una separaci�n
    new GLUI_StaticText( glui, "" );

    // A�ade un panel con texto con el valor de la selecci�n
    GLUI_Panel *panel0 = new GLUI_Panel(glui, "Seleccion");
    GLUI_RadioGroup *radioGroup = new GLUI_RadioGroup(panel0, &sel, SEL_ID, controlCallback);
    glui->add_radiobutton_to_group(radioGroup, "NINGUNO");


    glui->add_radiobutton_to_group(radioGroup, "COCHE 1");
    glui->add_radiobutton_to_group(radioGroup, "COCHE 2");


    // A�ade una separaci�n
    new GLUI_StaticText( glui, "" );

    obj_panel = new GLUI_Rollout(glui, "Propiedades", true );

    /***** Control para las propiedades de escena *****/

    new GLUI_Checkbox( obj_panel, "Modo Alambrico", &escena.wireframe, 1, controlCallback );
    glui->add_column_to_panel(obj_panel, true);
    new GLUI_Checkbox( obj_panel, "Culling", &escena.culling, 1, controlCallback );
    new GLUI_Checkbox( obj_panel, "Z Buffer", &escena.z_buffer, 1, controlCallback );

    /******** A�ade controles para las luces ********/

    // A�ade una separaci�n
    new GLUI_StaticText( glui, "" );

    GLUI_Rollout *roll_lights = new GLUI_Rollout(glui, "Luces", true );

    GLUI_Panel *light0 = new GLUI_Panel( roll_lights, "Luz 1" );
    GLUI_Panel *light1 = new GLUI_Panel( roll_lights, "Luz 2" );

    new GLUI_Checkbox( light0, "Encendida", &light0_enabled, LIGHT0_ENABLED_ID, controlCallback );
    light0_spinner = new GLUI_Spinner( light0, "Intensidad:", &light0_intensity,
                            LIGHT0_INTENSITY_ID, controlCallback );
    light0_spinner->set_float_limits( 0.0, 1.0 );
    GLUI_Scrollbar *sb;
    sb = new GLUI_Scrollbar( light0, "X",GLUI_SCROLL_HORIZONTAL,
                            &escena.light0_position[0],LIGHT0_POSITION_ID,controlCallback);
    sb->set_float_limits(-100,100);
    sb = new GLUI_Scrollbar( light0, "Y",GLUI_SCROLL_HORIZONTAL,
                            &escena.light0_position[1],LIGHT0_POSITION_ID,controlCallback);
    sb->set_float_limits(-100,100);
    sb = new GLUI_Scrollbar( light0, "Z",GLUI_SCROLL_HORIZONTAL,
                            &escena.light0_position[2],LIGHT0_POSITION_ID,controlCallback);
    sb->set_float_limits(-100,100);

    new GLUI_Checkbox( light1, "Encendida", &light1_enabled, LIGHT1_ENABLED_ID, controlCallback );
    light1_spinner = new GLUI_Spinner( light1, "Intensidad:", &light1_intensity,
                            LIGHT1_INTENSITY_ID, controlCallback );
    light1_spinner->set_float_limits( 0.0, 1.0 );
    sb = new GLUI_Scrollbar( light1, "X",GLUI_SCROLL_HORIZONTAL,
                            &escena.light1_position[0],LIGHT1_POSITION_ID,controlCallback);
    sb->set_float_limits(-100,100);
    sb = new GLUI_Scrollbar( light1, "Y",GLUI_SCROLL_HORIZONTAL,
                            &escena.light1_position[1],LIGHT1_POSITION_ID,controlCallback);
    sb->set_float_limits(-100,100);
    sb = new GLUI_Scrollbar( light1, "Z",GLUI_SCROLL_HORIZONTAL,
                            &escena.light1_position[2],LIGHT1_POSITION_ID,controlCallback);
    sb->set_float_limits(-100,100);


    // A�ade una separaci�n
    new GLUI_StaticText( glui, "" );

    /***  Rollout de Opciones ***/
    GLUI_Rollout *options = new GLUI_Rollout(glui, "Opciones", false );
    new GLUI_Checkbox( options, "Dibujar Coche", &escena.show_car );
    new GLUI_Checkbox( options, "Dibujar Ruedas", &escena.show_wheels );
    new GLUI_Checkbox( options, "Dibujar Carretera", &escena.show_road );


    /*** Disable/Enable botones ***/
    // A�ade una separaci�n
    new GLUI_StaticText( glui, "" );
    new GLUI_Checkbox( glui, "Permitir Movimiento", &enable_panel2 );
    // A�ade una separaci�n
    new GLUI_StaticText( glui, "" );
    new GLUI_Button( glui, "Resetear Posicion", RESET_ID, controlCallback );

    // A�ade una separaci�n
    new GLUI_StaticText( glui, "" );

    new GLUI_Separator( glui );

     // A�ade una separaci�n
    new GLUI_StaticText( glui, "" );

    new GLUI_StaticText( glui, "  Autor:" );
    new GLUI_StaticText( glui, "  2012-2022 (C) Juan Antonio Puchol  " );

    // A�ade una separaci�n
    new GLUI_StaticText( glui, "" );

    new GLUI_Separator( glui );

    // A�ade una separaci�n
    new GLUI_StaticText( glui, "" );

    /****** A 'quit' button *****/
    new GLUI_Button( glui, "Salir", 0,(GLUI_Update_CB)exit );

    // Crea la subventana inferior
    glui2 = GLUI_Master.create_glui_subwindow( window_id, GLUI_SUBWINDOW_BOTTOM );

    /**** Link windows to GLUI, and register idle callback ******/
    glui->set_main_gfx_window( window_id );
    glui2->set_main_gfx_window( window_id );

    view_rot = new GLUI_Rotation(glui2, "Rotacion Escena", escena.view_rotate );
    view_rot->set_spin( 1.0 );
    new GLUI_Column( glui2, false );
    GLUI_Translation *trans_xy = new GLUI_Translation(glui2, "Traslacion Escena XY", GLUI_TRANSLATION_XY, escena.view_position );
    trans_xy->set_speed( .005 );
    new GLUI_Column( glui2, false );
    GLUI_Translation *trans_x =  new GLUI_Translation(glui2, "Traslacion Escena X", GLUI_TRANSLATION_X, escena.view_position );
    trans_x->set_speed( .005 );
    new GLUI_Column( glui2, false );
    GLUI_Translation *trans_y = new GLUI_Translation( glui2, "Traslacion Escena Y", GLUI_TRANSLATION_Y, &escena.view_position[1] );
    trans_y->set_speed( .005 );
    new GLUI_Column( glui2, false );
    GLUI_Translation *trans_z = new GLUI_Translation( glui2, "Traslacion Escena Z", GLUI_TRANSLATION_Z, &escena.scale );
    trans_z->set_speed( .005 );

}

/**************************************** TGui::ControlCallback() *******************/

void __fastcall TGui::ControlCallback( int control )
{
    switch (control) {
        case LIGHT0_ENABLED_ID: {
            if ( light0_enabled )
                light0_spinner->enable();
            else
                light0_spinner->disable();
            break;
        }
        case LIGHT1_ENABLED_ID: {
            if ( light1_enabled )
                light1_spinner->enable();
            else
                light1_spinner->disable();
            break;
        }
        case LIGHT0_INTENSITY_ID: {

            float v[] = {
                escena.light0_diffuse[0],  escena.light0_diffuse[1],
                escena.light0_diffuse[2],  escena.light0_diffuse[3] };

            v[0] *= light0_intensity;
            v[1] *= light0_intensity;
            v[2] *= light0_intensity;
            break;
        }
        case LIGHT1_INTENSITY_ID: {

            float v[] = {
                escena.light1_diffuse[0],  escena.light1_diffuse[1],
                escena.light1_diffuse[2],  escena.light1_diffuse[3] };

            v[0] *= light1_intensity;
            v[1] *= light1_intensity;
            v[2] *= light1_intensity;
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
        case RESET_ID: {
            memcpy(escena.view_position,view_position_c,3*sizeof(float));
            view_rot->reset();
            escena.scale = 100.0;
            break;
        }
        case SEL_ID: {
            escena.seleccion = sel;
            //GLUI_Master.SetFocus(true);
            glutSetWindow( glui->get_glut_window_id() );
            break;
        }
  } // switch
}

/***************************************** TGui::Idle() ***********/

void __fastcall TGui::Idle( void )
{
  /* According to the GLUT specification, the current window is
     undefined during an idle callback.  So we need to explicitly change
     it if necessary */
  if ( glutGetWindow() != window_id )
    glutSetWindow(window_id);

  /*  GLUI_Master.sync_live_all();  -- not needed - nothing to sync in this
                                       application  */
    if (enable_panel2)

        glui2->enable();
    else
        glui2->disable();

  glutPostRedisplay();
}

/**************************************** TGui::reshape() *************/

void __fastcall TGui::Reshape( int xx, int yy )
{
    int x, y, ancho, alto;
    GLUI_Master.get_viewport_area( &x, &y, &ancho, &alto );
    glViewport( x, y, ancho, alto );

    // !!!!! ATENCI�N: comprobar que alto no sea 0, sino divisi�n por 0 !!!!!!
    escena.xy_aspect = (float)ancho / (float)alto;
    escena.projectionMatrix = glm::perspective(45.0f, escena.xy_aspect, 0.1f, 1000.0f);
    glUniformMatrix4fv(escena.uProjectionMatrixLocation, 1, GL_FALSE, glm::value_ptr(escena.projectionMatrix));

    //std::cout << "xy aspect: " << escena.xy_aspect << std::endl;

    glutPostRedisplay();
}

/***************************************** gui::motion() **********/

void __fastcall TGui::Motion(int x, int y )
{
    glutPostRedisplay();
}

/***************************************** gui::Mouse() **********/

void __fastcall TGui::Mouse(int button, int button_state, int x, int y )
{
    escena.Pick3D(x, y);
}

