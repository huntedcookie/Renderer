#version 330 core
out vec4 FragColor;
in float height;

void main() {
    FragColor = vec4(height, height, 1.0, 1.0);
}