@shad_type vertex
#version 330 core

layout(location = 0) in vec3 a_Position;
layout(location = 1) in vec4 a_Color;
layout(location = 2) in vec2 a_TexCoord;

uniform mat4 u_view_x_projection;
uniform mat4 u_transform;

out vec2 o_TexCoord;
out vec4 o_Color;

void main()
{
    o_Color = a_Color;
	o_TexCoord = a_TexCoord;
	gl_Position = u_view_x_projection * vec4(a_Position, 1.0);
}

@shad_type fragment
#version 330 core

layout(location = 0) out vec4 color;

in vec2 o_TexCoord;
in vec4 o_Color;

uniform vec4 u_Color;
uniform sampler2D u_Texture;

void main()
{
	color = o_Color;
}
