#include "../header.h"

t_tuple normal_at_sphere(t_tuple p)
{
    t_tuple object_normal;
    t_tuple norm;

    object_normal = subtract_tuples(p, point(0,0,0));
    norm = normalize(object_normal);
    return (norm);
}

t_tuple sp_normal_at(t_matrix tr, t_tuple world_point)
{
        t_matrix        inv;
        t_tuple         object_point;
        t_tuple         object_normal;
        t_matrix        inv_t;
        t_tuple         world_normal;

        inv = inverse(tr);
        object_point = multi_matrix_tuple(inv, world_point);
        object_normal = subtract_tuples(object_point, point(0, 0, 0));
        inv_t = transposing_matrix(inv);
        world_normal = multi_matrix_tuple(inv_t, object_normal);
        world_normal.w = 0.0;
        world_normal = normalize(world_normal);
        // (void)tr;
        // world_normal = subtract_tuples(world_point, point(0, 0, 0));
        return world_normal;
}

t_tuple reflect(t_tuple in, t_tuple normal)
{
        t_tuple         result;
        double          dot;
     
        dot = dot_product(in, normal);
        result.x = in.x - 2 * dot * normal.x;
        result.y = in.y - 2 * dot * normal.y;
        result.z = in.z - 2 * dot * normal.z;
        result.w = 0;
        return(result);
}

t_light point_light(t_tuple position, t_color intensity)
{
        t_light light;

        light.position = position;
        light.intensity = intensity;
        return light;
}

t_material      material(void)
{
        t_material      m;

        m.color = (t_color){1, 1, 1};  // white
        // m.ambient = 0.1;
        m.diffuse = 0.9;
        m.specular = 0.9;
        m.shininess = 200.0;
        m.reflective = 0.0;
        m.pattern.valid = 0;
        return m;
}
// calculates the diffuse lighting contribution (scattered light on the surface)
static t_color  calc_diffuse(t_material m, t_color eff_color,
		t_tuple lightv, t_tuple normalv)
{
        double	light_dot_normal;    
   
        light_dot_normal = dot_product(lightv, normalv);
        if (light_dot_normal < 0)
                return (testcolor(0, 0, 0));
        return (multiply_color(eff_color, m.diffuse * light_dot_normal));
}
// calculates the specular lighting contribution (shiny highlights / reflections)
static t_color	calc_specular(t_comps c, t_light light, t_tuple lightv)
{ 
	t_tuple	neg_lightv;
	t_tuple	reflectv;
	double	reflect_dot_eye;
	double	factor;
        double  specular;

	neg_lightv = negate(lightv);
	reflectv = reflect(neg_lightv, c.normalv);
	reflect_dot_eye = dot_product(reflectv, c.eyev);
	if (reflect_dot_eye <= 0)
		return (testcolor(0, 0, 0));
	factor = pow(reflect_dot_eye, c.material.shininess);
        if(c.bump_img.img || c.img.img)
                specular = 0.1;
        else
                specular = c.material.specular;
	return (multiply_color(light.intensity, specular * factor));
}
// combines ambient, diffuse, and specular to get the final lit color
// t_color lighting(t_material m, t_object object, t_light light,
//                  t_tuple point, t_tuple eyev, t_tuple normalv, bool in_shadow)
// {
//     t_color basic_color;
//     t_color eff_color;
//     t_color ambient;
//     t_color diffuse;
//     t_color specular;
//     t_tuple lightv;

//     // ✅ Determine the base color (pattern or solid)
//     if (m.pattern.valid)
//         basic_color = pattern_at_shape(m.pattern, object, point);    
//     else
//         basic_color = m.color;

//     eff_color = multiply_two_color(basic_color, light.intensity);
//     ambient = multiply_color(eff_color, m.ambient);

//     if (in_shadow)
//         return (ambient);

//     lightv = normalize(subtract_tuples(light.position, point));

//     diffuse = calc_diffuse(m, eff_color, lightv, normalv);
//     specular = calc_specular(m, light, lightv, eyev, normalv);

//     return (addition_color(addition_color(ambient, diffuse), specular));
// }

t_color	lighting(t_world w, t_light light, t_comps c, bool in_shadow)
{
        t_color basic_color;
        t_color eff_color;
        t_color ambient;
        t_color diffuse;
        t_color specular;
        t_tuple lightv;


    // ✅ Determine the base color (pattern or solid)
        if (c.material.pattern.valid)
                basic_color = pattern_at_shape(c.material.pattern, c.obj, c.over_point);    
        else
                basic_color = c.material.color;
	eff_color = multiply_two_color(basic_color, light.intensity);
	ambient = multiply_two_color(basic_color, w.ambient);
        if (in_shadow)
                return (ambient);
	lightv = normalize(subtract_tuples(light.position, c.over_point));
	diffuse = calc_diffuse(c.material, eff_color, lightv, c.normalv);
	specular = calc_specular(c, light, lightv);
	return (addition_color(addition_color(ambient, diffuse), specular));
}


// : Lighting with the eye between the light and the surface
// t_color eye_bt_light_surf(void)
// {
//         t_tuple position   = point(0, 0, 0);  // the surface point
//         t_tuple eyev       = vector(0, 0, -1);
//         t_tuple normalv    = vector(0, 0, -1);
//         t_light light      = point_light(point(0, 0, -10), testcolor(1, 1, 1));
//         t_material m       = material();        
//         return lighting(m, light, position, eyev, normalv);
// }
// // Lighting with the eye between light and surface, eye offset 45°
// t_color test2_eye(void)
// {
//         t_tuple position   = point(0, 0, 0);
//         t_tuple eyev       = vector(0, sqrt(2)/2, -sqrt(2)/2);
//         t_tuple normalv    = vector(0, 0, -1);
//         t_light light      = point_light(point(0, 10, -10), testcolor(1, 1, 1));
//         t_material m       = material();        
//         return lighting(m, light, position, eyev, normalv);
// }
// // Lighting with eye opposite surface, light offset 45
// t_color test3_eye(void)
// {
//         t_tuple position   = point(0, 0, 0);
//         t_tuple eyev       = vector(0, 0, -1);
//         t_tuple normalv    = vector(0, 0, -1);
//         t_light light      = point_light(point(0, 0, -10), testcolor(1, 1, 1));
//         t_material m       = material();        
//         return lighting(m, light, position, eyev, normalv);
// }      

// // Lighting with eye in the path of the reflection vector
// t_color test4_eye(void)
// {
//         t_tuple position   = point(0, 0, 0);
//         t_tuple eyev       = vector(0, -sqrt(2)/2, -sqrt(2)/2);
//         t_tuple normalv    = vector(0, 0, -1);
//         t_light light      = point_light(point(0, 10, -10), testcolor(1, 1, 1));
//         t_material m       = material();        
//         return lighting(m, light, position, eyev, normalv);
// }
// // Lighting with the light behind the surface
// t_color test5_eye(void)
// {
//         t_tuple position   = point(0, 0, 0);
//         t_tuple eyev       = vector(0, 0, -1);
//         t_tuple normalv    = vector(0, 0, -1);
//         t_light light      = point_light(point(0, 0, 10), testcolor(1, 1, 1));
//         t_material m       = material();        
//         return lighting(m, light, position, eyev, normalv);
// }

// t_tuple normal_at(t_object s, t_tuple world_point)
// {
//         t_matrix        inv;
//         t_tuple         object_point;
//         t_tuple         object_normal;
//         t_matrix        invt;
//         t_tuple         world_normal;

//         world_normal = vector(0,0,0);
//         if(s.type == SPHERE)
//         {
//                 inv = inverse(s.shape.sp.transform_s);
//                 object_point = multi_matrix_tuple(inv, world_point);
//                 object_normal = subtract_tuples(object_point, point(0, 0, 0));
//                 invt = transposing_matrix(inv);
//                 world_normal = multi_matrix_tuple(invt, object_normal);
//                 world_normal.w = 0.0;
//                 world_normal = normalize(world_normal);
//         }
//         return (world_normal);
// }
