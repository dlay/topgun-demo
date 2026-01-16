#version 410 core

layout(location = 0) in vec3 vPos;
layout(location = 1) in vec2 vTexCoords;

uniform vec2 uSize;

uniform mat4 uProjection;
uniform mat4 uView;
uniform mat4 uModel;


out vec3 fPos;
out vec2 fTexCoords;

void main()
{
	vec3 camRight = vec3(uView[0][0], uView[1][0], uView[2][0]);
	vec3 camUp = vec3(uView[0][1], uView[1][1], uView[2][1]);
	vec3 pos = vec3(uModel[3][0], uModel[3][1], uModel[3][2]);
	pos = pos + camRight * vPos.x * uSize.x + camUp * vPos.y * uSize.y;
	gl_Position = uProjection * uView * vec4(pos, 1);
	fPos = pos;
	fTexCoords = vTexCoords;
}
