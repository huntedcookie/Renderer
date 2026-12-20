#version 330 core
layout(triangles) in;
layout(triangle_strip, max_vertices = 3) out;

in VS_OUT {
    vec3 world_pos;
} gs_in[];

out float normal;

vec3 GetNormal() {
    vec3 a = vec3(gs_in[0].world_pos) - vec3(gs_in[1].world_pos);
    vec3 b = vec3(gs_in[2].world_pos) - vec3(gs_in[1].world_pos);
    return normalize(cross(a, b));
}

void main() {
    vec3 normal_vector = GetNormal();
    normal_vector = normalize(normal_vector);
    vec3 light_direction = vec3(0.0, -1.0, 1.0);
    light_direction = normalize(light_direction);
    normal = dot(normal_vector, light_direction);
    normal += 1.0;
    normal *= 0.5;

    gl_Position = gl_in[0].gl_Position;
    EmitVertex();
    gl_Position = gl_in[1].gl_Position;
    EmitVertex();
    gl_Position = gl_in[2].gl_Position;
    EmitVertex();
    EndPrimitive();
}