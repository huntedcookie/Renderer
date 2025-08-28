#version 330 core
layout(location = 0) in vec3 aPos;
uniform mat4 mvp;

out float height;

float rand(vec2 pos_xz) {
    return fract(sin(dot(pos_xz, vec2(12.9898, 78.233))) * 43758.5453);
};

void main() {
    float height_offset = rand(aPos.xz);
    height = aPos.y;

    gl_Position = mvp * vec4(aPos.x, height, aPos.z, 1.0);
}