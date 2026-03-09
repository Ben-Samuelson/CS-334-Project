#version 460
out vec4 FragColor;

uniform ivec2 u_resolution;
uniform float u_fov;
uniform float u_threshold;
uniform int u_max_iter;

vec3 get_ray_dir()
{
    float aspect_ratio = float(u_resolution.x) / float(u_resolution.y);
    vec2 uv = gl_FragCoord.xy / u_resolution.xy;

    float height = 2.0f * tan(u_fov / 2.0f);
    float width = height * aspect_ratio;

    // everything would be scaled by focal distance, so it is treated as 1.0f
    vec3 ray_dir;
    ray_dir.x = (uv.x - 0.5f) * width;
    ray_dir.y = (uv.y - 0.5f) * height;
    ray_dir.z = 1.0f;

    return normalize(ray_dir);
}

float sphere_sdf(vec3 coords, vec3 sphere_center, float sphere_radius)
{
    return length(coords - sphere_center) - sphere_radius;
}

float sdf(vec3 coords)
{
    vec3 sphere_center = vec3(0.0f, 0.0f, 1.5f);
    float sphere_radius = 1.0f;
    return sphere_sdf(coords, sphere_center, sphere_radius);
}

void main()
{
    vec3 ray = vec3(0.0f);
    vec3 ray_dir = get_ray_dir();
    float ray_distance = 1.0f / 0.0f;

    for (int iter = 0; iter < u_max_iter; iter++)
    {
        ray_distance = sdf(ray);

        if (ray_distance < u_threshold)
        {
            FragColor = vec4(1.0f);
            return;
        }
        else
        {
            ray += ray_dir * ray_distance;
        }
    }

    FragColor = vec4(0.0f);
}
