#include "../core/header.h"

// #define EPSILON 1e-6

// returns true if the point is in shadow w.r.t. given light
bool is_shadowed(t_world world, t_tuple point, t_light light)
{
	t_tuple	v;
	double	distance_to_light;
	t_tuple	direction;
	t_ray	shadow_ray;
	t_intersections	xs;
	t_intersection	h;

	v = subtract_tuples(light.position, point);
	distance_to_light = magnitude(v);
	direction = normalize(v);
	shadow_ray = creat_ray(point, direction);
	xs = intersect_world(world, shadow_ray);
	h = hit(xs);
	if (h.valid && h.t < distance_to_light)
                return true;
	return false;
}
// t_color lighting_srf_shadow(void)
// {
//         t_tuple position   = point(0, 0, 0);// the surface point
//         t_tuple eyev       = vector(0, 0, -1);
//         t_tuple normalv    = vector(0, 0, -1);
//         t_light light      = point_light(point(0, 0, -10), testcolor(1, 1, 1));
//         t_material m       = material();
//         bool in_shadow = true;       
//         return lighting(m, light, position, eyev, normalv,in_shadow);
// }

// void test_no_shadow(void)
// {
//         t_world world;
//         t_tuple p;
//         bool shadow;

//         world = default_world();
//         p = point(0, 10, 0);
//         shadow = is_shadowed(world, p);
//         if(shadow == false)
//                 printf("\nthe point is clear\n");
//         else
//                 printf("\nthe point is shadowed\n");
// }
// void test_with_shadow(void)
// {
//         t_world world;
//         t_tuple p;
//         bool shadow;

//         world = default_world();
//         p = point(10, -10, 10);
//         shadow = is_shadowed(world, p);
//         if(shadow == false)
//                 printf("\nthe point is clear\n");
//         else
//                 printf("\nthe point is shadowed\n");
// }
// void test2_no_shadow(void)
// {
//         t_world world;
//         t_tuple p;
//         bool shadow;

//         world = default_world();
//         p = point(-20, 20, -20);
//         shadow = is_shadowed(world, p);
//         if(shadow == false)
//                 printf("\nthe point is clear\n");
//         else
//                 printf("\nthe point is shadowed\n");
// }
// void test3_no_shadow(void)
// {
//         t_world world;
//         t_tuple p;
//         bool shadow;

//         world = default_world();
//         p = point(-2, 2, -2);
//         shadow = is_shadowed(world, p);
//         if(shadow == false)
//                 printf("\nthe point is clear\n");
//         else
//                 printf("\nthe point is shadowed\n");
// }

// int main(void)
// {
//     printf("---- Shadow tests ----\n");

//     printf("\nTest 1: no shadow (nothing between point and light)\n");
//     test_no_shadow();

//     printf("\nTest 2: with shadow (sphere blocks light)\n");
//     test_with_shadow();

//     printf("\nTest 3: no shadow (light is between point and objects)\n");
//     test2_no_shadow();

//     printf("\nTest 4: no shadow (object is behind the point)\n");
//     test3_no_shadow();

//     printf("\n---- Tests finished ----\n");
//     return 0;
// }


// void test_shade_hit_in_shadow(void)
// {
//         t_light light = point_light(point(0,0,-10), testcolor(1, 1, 1));
//         t_sphere s1 = creat_sphere(1);
//         s1.material = material();
//         t_object o1;
//         o1.type = SPHERE;
//         o1.shape.sp = s1;
//         o1.material = s1.material;
        
//         t_sphere s2 = creat_sphere(2);
//         s2.transform_s = translation(0, 0, 10);
//         s2.material = material();
//         t_object o2;
//         o2.type = SPHERE;
//         o2.shape.sp = s2;
//         o2.material = s2.material;
//         t_object object[2] = {o1, o2};
//         t_world world = creat_world(object, light, 2);
//         t_ray r = creat_ray(point(0, 0, 5), vector(0, 0, 1));
//         t_intersection i = ff_intersection(4, o2);
//         t_comps comps = prepare_computations(i, r);
//         t_color result = shade_hit(world, comps);
//         t_color expected = testcolor(0.1, 0.1, 0.1);
//         if (!color_equal(result, expected))
//         {
//             printf("shade_hit shadow test failed: got (%.2f, %.2f, %.2f), expected (0.1,0.1,0.1)\n",
//                    result.red, result.green, result.blue);
//         }
//         else
//         {
//             printf("shade_hit shadow test passed!\n");
//         }
// }
// // int main(void)
// // {
// //     printf("---- Shadow tests ----\n");

// //     printf("\nTest 1: no shadow (nothing between point and light)\n");
// //     test_no_shadow();

// //     printf("\nTest 2: with shadow (sphere blocks light)\n");
// //     test_with_shadow();

// //     printf("\nTest 3: no shadow (light is between point and objects)\n");
// //     test2_no_shadow();

// //     printf("\nTest 4: no shadow (object is behind the point)\n");
// //     test3_no_shadow();

// //     printf("\nTest 5: shade_hit() with intersection in shadow\n");
// //     test_shade_hit_in_shadow();

// //     printf("\n---- Tests finished ----\n");

// //     return 0;
// // }
