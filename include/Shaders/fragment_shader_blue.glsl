#version 330 core
out vec4 FragColor;
in float height;
uniform int debug_highlight;

void main() {
    FragColor = vec4(height, float(debug_highlight), 1.0, 1.0);
}