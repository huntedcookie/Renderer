#version 330 core
layout(location = 0) in vec3 aPos;
uniform mat4 mvp;

out VS_OUT {
    vec3 world_pos;
} vs_out;

void main() {
    vs_out.world_pos = aPos;
    gl_Position = mvp * vec4(aPos.x, aPos.y, aPos.z, 1.0);
}