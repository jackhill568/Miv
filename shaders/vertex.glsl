#version 460 core

void main() {
    vec2 vertices[3] = vec2[](
        vec2(-1.0, -1.0),
        vec2(3.0, -1.0),
        vec2(-1.0, 3.0)
    );
    
    vec2 pos = vertices[gl_VertexID];
    gl_Position = vec4(pos, 0.0, 1.0);
}

