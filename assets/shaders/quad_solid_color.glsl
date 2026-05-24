@shad_type vertex
#version 330 core

layout(location = 0) in vec3 a_Position;
layout(location = 1) in vec4 a_Color;

uniform mat4 u_view_x_projection;
uniform mat4 u_transform;

out vec4 oColor;

void main()
{
    oColor = a_Color;
	gl_Position = u_view_x_projection * u_transform * vec4(a_Position, 1.0);
}

@shad_type fragment
#version 330 core

out vec4 color;

in vec4 oColor;

uniform vec4 u_Color;

void main()
{
	color = u_Color;
}
