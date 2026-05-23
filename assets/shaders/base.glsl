@shad_type vertex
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


@shad_type fragment
#version 330 core
out vec4 FragColor;

in vec4 oColor;
in vec2 oTexCoord;
uniform sampler2D u_tex;

void main() {
    // SDF to quad --> circle
    vec2 uv = oTexCoord;
    float distance = length(uv - vec2(0.5));
    float radius = 0.5;
    float thickness = 0.001;

    float alpha = 1.0 - smoothstep(radius - thickness, radius, distance);
    if (distance > radius) discard;

    vec4 texColor = texture(u_tex, oTexCoord);
    texColor.a *= alpha;
    FragColor = texColor;
}
