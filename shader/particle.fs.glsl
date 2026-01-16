#version 410 core

in vec3 fPos;
in float fAge;
in vec2 fTexCoords;

uniform sampler2D uQuadTex;
uniform float uLifespan;

out vec4 color;

void main()
{
	float a = fAge / uLifespan;
	color = texture(uQuadTex, fTexCoords);
	color = color * a;
	// color = vec4(a);
}