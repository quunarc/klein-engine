@shad_type vertex
#version 330 core

layout(location = 0) in vec3 a_Position;
layout(location = 2) in vec2 a_TexCoord;

uniform mat4 u_view_x_projection;
uniform mat4 u_transform;

out vec2 o_TexCoord;

void main()
{
	o_TexCoord = a_TexCoord;
	gl_Position = u_view_x_projection * u_transform * vec4(a_Position, 1.0);
}

@shad_type fragment
#version 330 core

layout(location = 0) out vec4 color;

in vec2 o_TexCoord;

uniform vec4 u_Color;
uniform sampler2D u_Texture;

float brightness = 0.0;
float contrast = 1.0;

void main()
{
    vec4 texColor = texture(u_Texture, o_TexCoord) * u_Color;

    // Contrast adjustment
    vec3 adjustedColor = (texColor.rgb - 0.5) * contrast + 0.5;
    adjustedColor += brightness;
    adjustedColor = clamp(adjustedColor, 0.0, 1.0);

	color = vec4(adjustedColor, texColor.a);
}
