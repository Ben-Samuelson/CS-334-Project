#version 460
out vec4 FragColor;

uniform ivec2 u_res;
uniform float u_fov;
uniform vec3 u_pos;
uniform mat3 u_cam_mat;

float THRESHOLD = 0.0001f;
int MAX_ITER = 1000;

struct Material
{
    float ambient;
    float diffuse;
    float specular;
    float shininess;
};

struct Light
{
    float ambient;
    float diffuse;
    float specular;
};

const vec3 object_color = { 1.0f, 0.5f, 0.25f };
const vec3 sky_color = { 0.549f, 0.737f, 0.788f };
// direction the light is *coming from*
const vec3 light_dir = normalize(vec3(1.0f, 1.0f, 1.0f));
const float sun_brightness = 1.5f;
const Material material = { 0.1f, 1.0f, 0.5f, 10.0f };
const Light light = { 1.0f, 1.0f, 0.5f };
const float fog_start_dist = 50.0f;
const float fog_end_dist = 200.0f;
const float fog_length = fog_end_dist - fog_start_dist;


vec3 get_ray_dir()
{
    float aspect_ratio = float(u_res.x) / float(u_res.y);
    vec2 uv = gl_FragCoord.xy / u_res.xy;

    float height = 2.0f * tan(radians(u_fov) / 2.0f);
    float width = height * aspect_ratio;

    // everything would be scaled by focal distance, so it is treated as 1.0f
    vec3 ray_dir;
    ray_dir.x = (uv.x - 0.5f) * width;
    ray_dir.y = (uv.y - 0.5f) * height;
    ray_dir.z = -1.0f;

    return u_cam_mat * normalize(ray_dir);
}

float cube_sdf(vec3 coords, float scale)
{
    return length(max(abs(coords) - scale, 0.0f));
}

float sphere_sdf(vec3 coords, vec3 sphere_center, float sphere_radius)
{
    return length(coords - sphere_center) - sphere_radius;
}

float sdf(vec3 coords)
{
    /*
    coords.x = mod(coords.x, 10.0f) - 5.0f;
    coords.y = mod(coords.y, 10.0f) - 5.0f;
    coords.z = mod(coords.z, 10.0f) - 5.0f;
    */

    // vec3 sphere_center = vec3(0.0f, 0.0f, -1.5f);
    /*
    vec3 sphere_center = vec3(1.0f, 1.0f, 1.0f);
    float sphere_radius = 1.0f;
    return sphere_sdf(coords, sphere_center, sphere_radius);
    */
    return cube_sdf(coords, 1.0f);
}

vec3 get_normal(vec3 coords)
{
    float step = 0.001f;

    vec3 normal;
    normal.x = sdf(vec3(coords.x + step, coords.y, coords.z)) - sdf(vec3(coords.x - step, coords.y, coords.z));
    normal.y = sdf(vec3(coords.x, coords.y + step, coords.z)) - sdf(vec3(coords.x, coords.y - step, coords.z));
    normal.z = sdf(vec3(coords.x, coords.y, coords.z + step)) - sdf(vec3(coords.x, coords.y, coords.z - step));

    return normalize(normal);
}

// all arguments should be normalized
vec3 phong_shading(vec3 light_dir, vec3 normal, vec3 ray_dir)
{
    vec3 ambient = object_color * material.ambient * light.ambient;
    vec3 diffuse = object_color * material.diffuse * light.diffuse * max(dot(light_dir, normal), 0.0f);

    float specular_base = max(pow(dot(-ray_dir, reflect(-light_dir, normal)), material.shininess), 0.0f);
    vec3 specular = sky_color * material.specular * light.specular * specular_base;

    return ambient + diffuse + specular;
}

// assumes 0 <= t <= 1
vec3 lerp(vec3 start, vec3 end, float t)
{
    return (1 - t) * start + t * end;
}

void main()
{
    vec3 ray = u_pos;
    vec3 ray_dir = get_ray_dir();
    float ray_travel = 0.0f;

    float ray_distance;
    for (int iter = 0; iter < MAX_ITER; iter++)
    {
        ray_distance = sdf(ray);
        ray += ray_dir * ray_distance;
        ray_travel = length(u_pos - ray);

        if (ray_travel > fog_end_dist)
        {
            break;
        }

        if (ray_distance < THRESHOLD)
        {
            vec3 color = phong_shading(light_dir, get_normal(ray), ray_dir);

            if (ray_travel < fog_start_dist)
            {
                FragColor = vec4(color, 1.0f);
            }
            else
            {
                FragColor = vec4(lerp(color, sky_color, (ray_travel - fog_start_dist) / fog_length), 1.0f);
            }
            return;
        }
    }

    float sunlight = dot(ray_dir, light_dir) * sun_brightness;
    sunlight = max(sunlight, 1.0f);
    FragColor = vec4(sunlight * sky_color, 1.0f);
}
