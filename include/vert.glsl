R"(#version 330 core

layout(location = 0) in vec2 in_pos;
layout(location = 1) in vec2 in_uv;

uniform mat4 transform;

out vec2 frag_uv;

void main()
{
	gl_Position = transform * vec4(in_pos, 0.0, 1.0);
	frag_uv = in_uv;
})";
