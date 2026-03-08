#version 460
out vec4 FragColor;

uniform int u_res_x;
uniform int u_res_y;

vec4 grid_color(vec2 uv, float grid_size, float aspect_ratio)
{
    uv.y *= aspect_ratio;
    ivec2 grid_coords = ivec2(uv * grid_size);

    if ((grid_coords.x % 2 == 1) || (grid_coords.y % 2 == 0))
    {
        return vec4(1.0);
    }
    else
    {
        return vec4(0.0);
    }
}

void main()
{
    int height = u_res_y;
    int width = u_res_x;

    float aspect_ratio = height / width;
    vec2 uv;
    uv.x = gl_FragCoord.x / width;
    uv.y = gl_FragCoord.y / height;
    float grid_size = width;

    FragColor = grid_color(uv, grid_size, aspect_ratio);
}
