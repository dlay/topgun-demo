#version 410 core

layout(lines) in;
layout(triangle_strip, max_vertices = 4) out;

uniform float uLineThickness;
uniform float uAnim;
uniform mat4 uProjection;
uniform mat4 uView;
uniform mat4 uModel;

in vec3 gPos[];
in vec3 gNormal[];
in int gIndex[];
out vec3 fPos;
out vec3 fNormal;
flat out int fIndex;

void main() {
	vec4 centerBot = gl_in[0].gl_Position;
	vec4 centerTop = gl_in[1].gl_Position;

	// bottom left
	if (gIndex[0] > uAnim) {
		gl_Position = centerBot + vec4(0.0, 0.0, -uLineThickness/2.5f, 0.0);
	} else {
		gl_Position = centerBot + vec4(0.0, 0.0, -uLineThickness, 0.0);
	}
	gl_Position = uProjection * uView * uModel * gl_Position;
	fPos = gPos[0];
	fNormal = gNormal[0];
	fIndex = gIndex[0];
	EmitVertex();

	// bottom right
	if (gIndex[0] > uAnim) {
		gl_Position = centerBot + vec4(0.0, 0.0, uLineThickness/2.5f, 0.0);
	} else {
		gl_Position = centerBot + vec4(0.0, 0.0, uLineThickness, 0.0);
	}
	gl_Position = uProjection * uView * uModel * gl_Position;
	fPos = gPos[0];
	fNormal = gNormal[0];
	fIndex = gIndex[0];
	EmitVertex();

	// top left
	if (gIndex[0] > uAnim) {
		gl_Position = centerTop + vec4(0.0, 0.0, -uLineThickness/2.5f, 0.0);
	} else {
		gl_Position = centerTop + vec4(0.0, 0.0, -uLineThickness, 0.0);
	}
	gl_Position = uProjection * uView * uModel * gl_Position;
	fPos = gPos[1];
	fNormal = gNormal[1];
	fIndex = gIndex[1];
	EmitVertex();

	// top right
	if (gIndex[0] > uAnim) {
		gl_Position = centerTop + vec4(0.0, 0.0, uLineThickness/2.5f, 0.0);
	} else {
		gl_Position = centerTop + vec4(0.0, 0.0, uLineThickness, 0.0);
	}
	gl_Position = uProjection * uView * uModel * gl_Position;
	fPos = gPos[1];
	fNormal = gNormal[1];
	fIndex = gIndex[1];
	EmitVertex();

	EndPrimitive();
}