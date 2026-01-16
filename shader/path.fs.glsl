#version 410 core

in vec3 fPos;
in vec3 fNormal;
flat in int fIndex;

uniform float uAnim;

out vec4 color;

void main()
{
	if (fIndex < uAnim) { 
		color = vec4(0.09f, 0.87f, 0.98f, 1.f);
	} else {
		if (mod(fIndex, 50.0f) >= 25.0f) {
			color = vec4(1.f, 1.f, 1.f, 1.f);
		} else {
			color = vec4(1.f, 1.f, 1.f, 0.f);
		}
	}
	if (fIndex < uAnim + 75.0f && fIndex > uAnim - 75.0f) {
		color = vec4(1.f, 1.f, 1.f, 0.f);
	}
}
