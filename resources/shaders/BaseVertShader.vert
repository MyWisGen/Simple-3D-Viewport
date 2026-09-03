#version 430 core
layout (location=0) in vec3 VertexPosition;
layout (location=1) in vec3 VertexColor;
out vec3 color;

uniform mat4 model;

void main()
{
    gl_Position = model * vec4(VertexPosition, 1.0);
    color = VertexColor;
}