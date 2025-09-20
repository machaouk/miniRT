#include "../core/header.h"

t_tuple normal_at_sphere(t_tuple p)
{
    t_tuple object_normal;
    t_tuple norm;

    object_normal = subtract_tuples(p, point(0,0,0));
    norm = normalize(object_normal);
    return (norm);
}

t_tuple normal_at_sphere_with_transform(t_matrix transform, t_tuple world_point)
{
    t_matrix inv;
    t_tuple object_point;
    t_tuple object_normal;
    t_matrix inv_t = transposing_matrix(inv);
    t_tuple world_normal = multi_matrix_tuple(inv_t, object_normal);

    inv = inverse(transform);
    object_point = multi_matrix_tuple(inv, world_point);
    object_normal = subtract_tuples(object_point, point(0, 0, 0));
    world_normal.w = 0.0;
    world_normal = normalize(world_normal);
    return world_normal;
}

t_tuple reflect(t_tuple in, t_tuple normal)
{
    t_tuple result;
    double dot;

    dot = dot_product(in, normal);
    result.x = in.x - 2 * dot * normal.x;
    result.y = in.y - 2 * dot * normal.y;
    result.z = in.z - 2 * dot * normal.z;
    result.w = 0;
    return(result);
}

t_light point_light(t_tuple position, t_color intensity) {
    t_light light;
    light.position = position;
    light.intensity = intensity;
    return light;
}

t_material material(void)
{
    t_material m;
    m.color = (t_color){1, 1, 1};  // white
    m.ambient = 0.1;
    m.diffuse = 0.9;
    m.specular = 0.9;
    m.shininess = 200.0;
    return m;
}

//: Lighting with the eye between the light and the surface
// t_color eye_bt_light_surf(void)
// {
//     t_tuple position   = point(0, 0, 0);
//     t_tuple eyev       = vector(0, 0, -1);
//     t_tuple normalv    = vector(0, 0, -1);
//     t_light light      = point_light(point(0, 0, -10), testcolor(1, 1, 1));
//     t_material m       = material();

    // return lighting(m, light, position, eyev, normalv);
// }