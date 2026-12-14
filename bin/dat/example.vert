#version 330 core

layout(location = 0) in vec3 vertexPosition_modelspace;
uniform vec2 uPosition;
uniform vec2 uViewOffset;
uniform float uScale;
uniform float uViewScale;

void main()
{
    vec2 position = (vertexPosition_modelspace.xy * uScale + uPosition) * uViewScale + uViewOffset;
    gl_Position = vec4(position, vertexPosition_modelspace.z, 1.0);
}
