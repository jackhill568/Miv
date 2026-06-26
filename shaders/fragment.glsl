#version 460

out vec4 FragColour;

layout (location = 0) uniform vec2 u_resolution;
layout (location = 1) uniform sampler2D texture1;

void main() {
	
	vec2 uv = gl_FragCoord.xy / u_resolution.xy;

	FragColour = texture(texture1, uv);
}
