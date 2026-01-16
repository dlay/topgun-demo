#version 410 core

layout(location = 0) in vec3 vPos;
layout(location = 1) in vec3 vNormal;

out vec3 gPos;
out vec3 gNormal;
out int gIndex;

void main()
{
	gl_Position = vec4(vPos, 1);
	gPos = vPos;
	gNormal = vNormal;
	gIndex = gl_VertexID;
}
