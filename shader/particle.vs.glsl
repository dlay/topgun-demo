#version 410 core

layout(location = 0) in vec3 vPos;
layout(location = 1) in vec2 vTexCoords;
layout(location = 2) in vec3 particlePos;
layout(location = 3) in vec2 particleData;

uniform float uSize;

uniform mat4 uProjection;
uniform mat4 uView;
uniform mat4 uModel;


out vec3 fPos;
out float fAge;
out vec2 fTexCoords;

// rodrigues rotation formula
// https://mathworld.wolfram.com/RodriguesRotationFormula.html
mat3 rotateZ(float angle, vec3 axis) {
    float cosA = cos(angle);
    float sinA = sin(angle);

	float x = axis.x;
	float y = axis.y;
	float z = axis.z;

    return mat3(
        cosA+x*x*(1-cosA), x*y*(1-cosA)-z*sinA, y*sinA+x*z*(1-cosA),
        z*sinA+x*y*(1-cosA), cosA+y*y*(1-cosA), -x*sinA+y*z*(1-cosA),
        -y*sinA+x*z*(1-cosA), x*sinA+y*z*(1-cosA), cosA+z*z*(1-cosA)
    );
}

void main()
{
	vec3 camRight = vec3(uView[0][0], uView[1][0], uView[2][0]);
	vec3 camUp = vec3(uView[0][1], uView[1][1], uView[2][1]);
	vec3 camDir = vec3(uView[0][2], uView[1][2], uView[2][2]);
	camRight = rotateZ(particleData.x, camDir) * camRight;
    camUp = rotateZ(particleData.x, camDir) * camUp;
	vec3 newPos = particlePos + camRight * vPos.x * uSize + camUp * vPos.y * uSize;
	gl_Position = uProjection * uView * vec4(newPos, 1);
	fPos = newPos;
	fTexCoords = vTexCoords;
	fAge = particleData.y;
}