#version 410 core

uniform bool uExplode;

out vec4 color;

void main()
{
	if (uExplode) {
		color = vec4(1, 0, 0, 1);
	} else {
		color = vec4(1, 1, 1, 1);
	}
}