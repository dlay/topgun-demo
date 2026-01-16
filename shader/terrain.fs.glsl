#version 410 core

in vec3 fPos;
in vec3 fNormal;

uniform vec3 sunPos;
uniform float uOffset;
uniform float uScale;
uniform float uRadarHeight;
uniform vec4 uRadarBoundary;

out vec4 color;

vec3 La                     = vec3(0.3, 0.3, 0.3);
vec3 ka                     = vec3(1.0, 1.0, 1.0);
vec3 Ld                     = vec3(0.7, 0.7, 0.7);
vec3 kd                     = vec3(1.0, 1.0, 1.0);

vec4 lighting(vec4 color) {
    vec3 lightDirSun = normalize(sunPos - fPos);

    vec3 sunLightDirection = max(dot(lightDirSun, fNormal), 0) * kd * Ld;

    vec3 ambientLight = ka * La;
    color *= vec4(sunLightDirection + ambientLight, 1);
    return color;
}

void main()
{
	// reverse terrain-offset and scale, h now in [0,1]
	float h = (fPos.y - uOffset) / uScale / 256.0;
	if (h <= 0.0001) {
		color = vec4(1,1,1,0);
		return;
	}
	// these parameters could be set elsewhere

	// height-lines
	float add = 0.0;
	if (mod(h, 0.05f) <= 0.002f) {
		add = 0.1;
	}

	// radar-line
	if (fPos.x > uRadarBoundary.x && fPos.x < uRadarBoundary.z
	&& fPos.z > uRadarBoundary.y && fPos.z < uRadarBoundary.w) {
		float l = h - uRadarHeight;
		float light = max(0.0, 0.005 / abs(l) - (1.08 - cos(l)));
 
		// kinda red/orange
		vec3 radarLine = vec3(1.0,0.1,0.05) * light;
		color = lighting(vec4(radarLine + mix(0.1, 0.8, h) + add, 1.f));
	} else {
		h = mix(0.1, 0.8, h) + add;
		color = lighting(vec4(h, h, h, 1.f));
	}
	

	// red grid in x and z
	if (mod(fPos.x, 64.f) <= 0.1f) {
		// color = vec4(1.f, 0.f, 0.f, 1.f);
	}

	if (mod(fPos.z, 32.f) <= 0.1f) {
		// color = vec4(1.f, 0.f, 0.f, 1.f);
	}
}
