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
    float thickness = 0.05;

    float alpha = 1.0 - smoothstep(radius - thickness, radius, distance);
    if (distance > radius) discard;

    vec4 texColor = texture(u_tex, oTexCoord);
    texColor.a *= alpha;
    FragColor = texColor;
}
