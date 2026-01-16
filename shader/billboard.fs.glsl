#version 410 core

in vec3 fPos;
in vec2 fTexCoords;

uniform float uAnim;
uniform sampler2D uQuadTex;

out vec4 color;

void main()
{
	color = texture(uQuadTex, fTexCoords);
}