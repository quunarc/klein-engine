#version 330 core
layout (location = 0) in vec3 aPos; // Input vertex data from CPU
layout (location = 1) in vec4 aColor;
layout (location = 2) in vec2 aTexCoord;

uniform mat4 view_proj;
uniform mat4 rotater;

out vec4 oColor;
out vec2 oTexCoord;

void main() {
    // Transform local vertex position to screen space
    gl_Position = view_proj * rotater * vec4(aPos, 1.0);
    oTexCoord = aTexCoord;
}
