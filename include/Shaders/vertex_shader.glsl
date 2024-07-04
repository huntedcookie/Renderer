#version 330 core
layout(location = 0) in vec3 aPos;
uniform mat4 mvp;

void main() {
    gl_Position = mix(vec4(aPos.x, aPos.y, aPos.z, 1.0), mvp * vec4(aPos.x, aPos.y, aPos.z, 1.0), 1.0);
}