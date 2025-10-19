#include "../header.h"

t_cylinder creat_cylinder(t_tuple center, t_tuple direction, double radius, double height)
{
    t_cylinder cyl;

    cyl.center = center;
    cyl.direction = normalize(direction);
    cyl.radius = radius;
    cyl.height = height;
    cyl.valid = true;
    cyl.transform_c = identity_matrix();
    cyl.minimum = 1;
    cyl.maximum = 2;
    cyl.closed = false;
    return(cyl);
}
t_tuple local_normal(t_cylinder cyl, t_tuple point)
{
    (void)cyl;
    t_tuple normal;
    t_tuple norm;

    normal = vector(point.x, 0, point.z);
    norm = normalize(normal);
    return(norm);
}
int check_cap(t_ray r, double t)
{
    double x;
    double z;

    x = r.origin.x + t * r.direction.x;
    z = r.origin.z + t * r.direction.z;
    if((x * x + z * z) <= 1.0)
        return (1);
    else
        return (0);
}

// in this test i can test the two part(test1&test2) by changing the ray direction and origin
// test1: Ray misses cylinder
// test2: Ray strikes cylinder
//test4&5:Minimum and Maximum Bounds& truncated Cylinders
// void test1()
// {
//     t_object cyl_obj;
//     cyl_obj.type = CYLINDER;
//     cyl_obj.shape.cyl = creat_cylinder(point(0,0,0), vector(0,1,0),1.0, INFINITY);
//     cyl_obj.shape.cyl.closed = true;
//     t_ray ray = creat_ray(point(0,-1,-2), normalize(vector(0,1,1)));
//     t_intersections xs = intersect(cyl_obj, ray);
//     printf("Test 1: Ray misses cylinder\n");
//     printf("xs.count = %d\n", xs.count);
//     // if (xs.count == 2 && fabs(xs.items[0].t - 5.0) < EPSILON && fabs(xs.items[1].t - 5.0) < EPSILON)
//     printf("t = (%.5f, %.5f)\n", xs.items[0].t, xs.items[1].t);
//     // else
//         // printf("Failed\n");
// }
//test3
// void test3()
// {
//     t_cylinder cyl;
//     t_tuple n;

//     cyl = creat_cylinder(point(0,0,0), vector(1,0,0),1.0, INFINITY);
//     n = local_normal(cyl, point(0,2,0.5));
//     printf("Test 3: Normal vector on cylinder surface at point (1,0,0)\n");
//     printf("n = (%.2f, %.2f, %.2f)\n", n.x, n.y, n.z);
// }
// int main()
// {
//     test3();
//     return(0);
// }
