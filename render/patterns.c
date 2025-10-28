#include "../header.h"

//It simply stores the two colors you want to alternate between.
t_pattern stripe_pattern(t_color a, t_color b)
{
    t_pattern pattern;

    pattern.a = a;
    pattern.b = b;
    pattern.valid = 1; //as valid
    pattern.transform_pat = identity_matrix();
    // pattern.at = &stripe_at; // function pointer assignment
    return(pattern);
}
//returns the color at a given point in space.
t_color stripe_at(t_pattern pattern, t_tuple point)
{
    if(!pattern.valid)
        return(testcolor(0, 0, 0));
    if (((int)round(point.x)) % 2 == 0)
        return(pattern.a);
    else
        return(pattern.b);
}
t_color	gradient_pattern(t_pattern gradient, t_tuple point)
{
	t_color	distance;
	double	fraction;

	distance = substract_color(gradient.b, gradient.a);
	fraction = point.x - floor(point.x);
	return (addition_color(gradient.a, multiply_color(distance, fraction)));
}

t_color	ring_pattern(t_pattern pattern, t_tuple point)
{
	if ((int)floor(sqrt(pow(point.x, 2) + pow(point.z, 2))) % 2 == 0)
		return (pattern.a);
	return (pattern.b);
}

// ...existing code...
// t_color pattern_at_shape(t_pattern pattern, t_object object, t_tuple world_point)
// {
//     t_tuple object_point;
//     t_tuple pattern_point;
//     t_color color;
//     t_matrix obj_transform;

//     // pick transform from the actual shape if  may be uninitialized
//     if (object.type == SPHERE)
//         obj_transform = object.shape.sp.transform_s;
//     else if (object.type == PLANE)
//         obj_transform = object.shape.pl.transform_p;
//     else if (object.type == CYLINDER)
//         obj_transform = object.shape.cyl.transform_c;
//     else if (object.type == CONE)
//         obj_transform = object.shape.cone.transform_c;
//     else
//         obj_transform = identity_matrix();

//     object_point = multi_matrix_tuple((obj_transform), world_point);
//     pattern_point = multi_matrix_tuple((pattern.transform_pat), object_point);

//     if (pattern.type == STRIPE)
//         color = stripe_at(pattern, pattern_point);
//     else if (pattern.type == GRADIENT)
//         color = gradient_pattern(pattern, pattern_point);
//     else if (pattern.type == RING)
//         color = ring_pattern(pattern, pattern_point);
//     else if (pattern.type == CHECKER)
//     {
//         if (((int)floor(world_point.x) + (int)floor(world_point.y) + (int)floor(world_point.z)) % 2 == 0)
//             color = pattern.a;
//         else
//             color = pattern.b;
//     }
//     else    
//         color = testcolor(0, 0, 0); // default black if unknown pattern type
//     return (color);
// }
// ...existing code...

t_matrix	get_object_transform(t_object object)
{
	if (object.type == SPHERE)
		return (object.shape.sp.transform_s);
	else if (object.type == PLANE)
		return (object.shape.pl.transform_p);
	else if (object.type == CYLINDER)
		return (object.shape.cyl.transform_c);
	else if (object.type == CONE)
		return (object.shape.cone.transform_c);
	return (identity_matrix());
}

t_color	get_pattern_color(t_pattern pattern, t_tuple p, t_tuple world_point)
{
	if (pattern.type == STRIPE)
		return (stripe_at(pattern, p));
	else if (pattern.type == GRADIENT)
		return (gradient_pattern(pattern, p));
	else if (pattern.type == RING)
		return (ring_pattern(pattern, p));
	else if (pattern.type == CHECKER)
	{
		if (((int)floor(world_point.x) + (int)floor(world_point.y)
				+ (int)floor(world_point.z)) % 2 == 0)
			return (pattern.a);
		return (pattern.b);
	}
	return (testcolor(0, 0, 0));
}

t_color	pattern_at_shape(t_pattern pattern, t_object object, t_tuple world_point)
{
	t_tuple		object_point;
	t_tuple		pattern_point;
	t_matrix	obj_transform;

	obj_transform = get_object_transform(object);
	object_point = multi_matrix_tuple(obj_transform, world_point);
	pattern_point = multi_matrix_tuple(pattern.transform_pat, object_point);
	return (get_pattern_color(pattern, pattern_point, world_point));
}

int color_equal(t_color color, t_color ref)
{
    if (fabs(color.red - ref.red) < EPSILON &&
        fabs(color.green - ref.green) < EPSILON &&
        fabs(color.blue - ref.blue) < EPSILON)
        return 1;
    else
        return 0;
}
//Scenario: A stripe pattern is constant in y
// void test1(void)
// {
//     t_pattern pattern;
//     t_color color1;
//     t_color color2;
//     t_color color3;

//     pattern = stripe_pattern(testcolor(1,1,1), testcolor(0, 0, 0));
//     color1 = stripe_at(pattern, point(0, 0, 0));
//     color2 = stripe_at(pattern, point(0, 1, 0));
//     color3 = stripe_at(pattern, point(0, 2, 0));
//     assert(color_equal(color1, testcolor(1,1,1)));
//     assert(color_equal(color2, testcolor(1,1,1)));
//     assert(color_equal(color3, testcolor(1,1,1)));
// }
// //Scenario: A stripe pattern is constant in z
// void test2(void)
// {
//     t_pattern pattern;
//     t_color color1;
//     t_color color2;
//     t_color color3;

//     pattern = stripe_pattern(testcolor(1,1,1), testcolor(0, 0, 0));
//     color1 = stripe_at(pattern, point(0, 0, 0));
//     color2 = stripe_at(pattern, point(0, 0, 1));
//     color3 = stripe_at(pattern, point(0, 0, 2));
//     assert(color_equal(color1, testcolor(1,1,1)));
//     assert(color_equal(color2, testcolor(1,1,1)));
//     assert(color_equal(color3, testcolor(1,1,1)));
// }
// // Scenario: A stripe pattern alternates in x
// void test3(void)
// {
//     t_pattern pattern;
//     t_color color1;
//     t_color color2;
//     t_color color3;
//     t_color color4;
//     t_color color5;
//     t_color color6;

//     pattern = stripe_pattern(testcolor(1,1,1), testcolor(0, 0, 0));
//     color1 = stripe_at(pattern, point(0, 0, 0));
//     color2 = stripe_at(pattern, point(0.9, 0, 0));
//     color3 = stripe_at(pattern, point(1, 0, 0));
//     color4 = stripe_at(pattern, point(-0.1, 0, 0));
//     color5 = stripe_at(pattern, point(-1, 0, 0));
//     color6 = stripe_at(pattern, point(-1.1, 0, 0));
//     assert(color_equal(color1, testcolor(1,1,1)));
//     assert(color_equal(color2, testcolor(1,1,1)));
//     assert(color_equal(color3, testcolor(0,0,0)));
//     assert(color_equal(color4, testcolor(0,0,0)));
//     assert(color_equal(color5, testcolor(0,0,0)));
//     assert(color_equal(color6, testcolor(1,1,1)));
// }
// void test_with_pattern(void)
// {
//     t_material m;
//     m = material();
//     m.pattern =  stripe_pattern(testcolor(1, 1, 1), testcolor(0, 0, 0));
//     m.ambient = 1.0;
//     m.diffuse = 0.0;
//     m.specular = 0.0;
//     t_tuple eyev = vector(0, 0, -1);
//     t_tuple normalv = vector(0, 0, -1);
//     t_light light =  point_light(point(0, 0,-10), testcolor(1, 1, 1));
//     t_color c1 = lighting(m, light, point(0.9, 0, 0), eyev, normalv, false);
//     t_color c2 =lighting(m, light, point(1.1, 0, 0), eyev, normalv, false);
//     printf("c1 = (%f, %f, %f)\n", c1.red, c1.green, c1.blue);
//     printf("c2 = (%f, %f, %f)\n", c2.red, c2.green, c2.blue);
// }
// int main(void) {
//     test_with_pattern();
//     return 0;
// }

// int main(void)
// {
//     test1();
//     test2();
//     test3();
//     printf("All tests passed.\n");
//     return 0;
// }


// t_color pattern_at_shape(t_pattern pattern, t_object object, t_tuple world_point)
// {
//     t_tuple object_point = multi_matrix_tuple(inverse(object.transform_obj), world_point);
//     t_tuple pattern_point = multi_matrix_tuple(inverse(pattern.transform_pat), object_point);
//     return stripe_at(pattern, pattern_point);
// }
//tests

void set_pattern_transform(t_pattern *pattern, t_matrix transform)
{
    pattern->transform_pat = transform;
}

bool is_equal(t_color a, t_color b)
{
    double eps = 0.0001;
    return (fabs(a.red - b.red) < eps &&
            fabs(a.green - b.green) < eps &&
            fabs(a.blue - b.blue) < eps);
}

// void test_with_obj_trans(void)
// {
//     printf("Test (object transform): ");
//     t_object object = creat_obj(SPHERE, creat_sphere(1));
//     set_transform(&object, scaling(2, 2, 2));
//     t_pattern pattern = stripe_pattern(testcolor(1, 1, 1), testcolor(0, 0, 0));
//     t_color c = stripe_at_object(pattern, object, point(1.5, 0, 0));
//     if (is_equal(c, testcolor(1, 1, 1)))
//         printf(" Passed\n");
//     else
//         printf(" Failed (got %f, %f, %f)\n", c.red, c.green, c.blue);
// }

// void test_with_pattern_trans(void)
// {
//     printf("Test (pattern transform): ");
//     t_object object = creat_obj(SPHERE, creat_sphere(1));
//     t_pattern pattern = stripe_pattern(testcolor(1, 1, 1), testcolor(0, 0, 0));
//     set_pattern_transform(&pattern, scaling(2, 2, 2));
//     t_color c = stripe_at_object(pattern, object, point(1.5, 0, 0));
//     if (is_equal(c, testcolor(1, 1, 1)))
//         printf(" Passed\n");
//     else
//         printf(" Failed (got %f, %f, %f)\n", c.red, c.green, c.blue);
// }

// void test_with_obj_pattern_trans(void)
// {
//     printf("Test (object + pattern transform): ");
//     t_object object = creat_obj(SPHERE, creat_sphere(1));
//     set_transform(&object, scaling(2, 2, 2));
//     t_pattern pattern = stripe_pattern(testcolor(1, 1, 1), testcolor(0, 0, 0));
//     set_pattern_transform(&pattern, translation(0.5, 0, 0));
//     t_color c = stripe_at_object(pattern, object, point(2.5, 0, 0));
//     if (is_equal(c, testcolor(1, 1, 1)))
//         printf(" Passed\n");
//     else
//         printf(" Failed (got %f, %f, %f)\n", c.red, c.green, c.blue);
// }

// int main(void)
// {
//     test_with_obj_trans();
//     test_with_pattern_trans();
//     test_with_obj_pattern_trans();
//     return 0;
// }
