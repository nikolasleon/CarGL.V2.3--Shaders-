#version 130
// ===========================================================================
//  SOMBREADO PLANO - Fragment Shader
// ---------------------------------------------------------------------------
//  Un fragment shader se ejecuta una vez por cada PIXEL que ocupa un triangulo.
//
//  Como v_Color se declaro "flat", llega SIN mezclar: todos los pixeles del
//  triangulo reciben el mismo color, el de uno de sus vertices.
//  (Debe declararse "flat" tambien aqui, igual que en el vertex shader.)
// ===========================================================================

flat in vec4 v_Color;

void main()
{
    gl_FragColor = v_Color;
}
