#version 410 core

layout(location = 0) in vec3 vPos;
layout(location = 1) in vec3 vNormal;

uniform mat4 uProjection;
uniform mat4 uView;
uniform mat4 uModel;

uniform float uCutoffPoint;
uniform vec2 uCutoffDirection;
uniform float uOffset;

out vec3 fPos;
out vec3 fNormal;

void main()
{
	vec3 pos = vPos;
	vec3 normal = vNormal;
	if (vPos.x < uCutoffPoint) {
		pos.y = uOffset;
		normal = vec3(-1.0, 0.0, 0.0);
	}
	if (vPos.x < uCutoffPoint + 1) {
		normal = vec3(-1.0, 0.0, 0.0);
	}
	gl_Position = uProjection * uView * uModel * vec4(pos, 1);
	fPos = pos;
	fNormal = normal;
}
