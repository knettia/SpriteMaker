R"(#version 330 core

in vec2 frag_uv;
out vec4 out_color;

uniform sampler2D tex;

void main()
{
	vec2 screen_pos = gl_FragCoord.xy;

	const float tile_size = 8.0;

	// Create checkerboard in screen space
	vec2 tile_coord = floor(screen_pos / tile_size);
	float checker = mod(tile_coord.x + tile_coord.y, 2.0);

	vec3 background_colour = mix(vec3(0.85), vec3(0.65), checker); // light/dark grey

	vec4 texel = texture(tex, frag_uv);

	// Blend the canvas on top of the checkerboard
	out_color = mix(vec4(background_colour, 1.0), texel, texel.a);
})";
