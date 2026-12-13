#version 130
// ===========================================================================
//  SOMBREADO DE GOURAUD - Fragment Shader
// ---------------------------------------------------------------------------
//  Un fragment shader se ejecuta una vez por cada PIXEL que ocupa un triangulo.
//
//  En Gouraud no hay que calcular nada aqui: el color ya se calculo en los
//  vertices y la tarjeta grafica lo ha mezclado (interpolado) para este pixel.
// ===========================================================================

in vec4 v_Color;        // Color interpolado entre los 3 vertices del triangulo

void main()
{
    gl_FragColor = v_Color;
}
