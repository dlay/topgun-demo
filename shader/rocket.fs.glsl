#version 410 core

in vec3 fPos;
in vec3 fNormal;

uniform float uAnim;

out vec4 color;

void main()
{
	color = vec4(1.f, 1.f, 0.f, 1.f);
}