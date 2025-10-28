#include "../header.h"

// t_cylinder create_cylinder(t_tuple c, t_tuple d, double r, double h)
// {
//     t_cylinder cyl;

//     cyl.center = c;
//     cyl.direction = normalize(d);
//     cyl.radius = r;
//     cyl.height = h;
//     cyl.valid = true;
//     cyl.transform_c = identity_matrix();
//     cyl.minimum = -1;
//     cyl.maximum = 1;
//     cyl.closed = 1;
//     cyl.material = material();             // must initialize all fields
//     cyl.material.color = testcolor(1, 0.2, 1);
//     return(cyl);
// }
t_tuple local_normal(t_cylinder cyl, t_tuple point)
{
    (void)cyl;
    t_tuple normal;
    t_tuple norm;

    normal = vector(point.x, 0, point.z);
    norm = normalize(normal);
    return(norm);
}
// ...existing code...
int check_cap(t_ray r, double t, double radius)
{
    double x;
    double z;

    (void)radius;
    x = r.origin.x + t * r.direction.x;
    z = r.origin.z + t * r.direction.z;
    // if ((x * x + z * z) <= (radius * radius) + EPSILON)
    //     return (1);
    if ((x * x + z * z) <= 1)
        return (1);
    return (0);
}
// ...existing code...
t_intersections intersect_caps(t_cylinder cyl, t_ray r, t_intersections xs)
{
    t_object cyl_obj;
    cyl_obj.type = CYLINDER;
    cyl_obj.shape.cyl = cyl;
    double t;
    if(cyl.closed == false || fabs(r.direction.y) < EPSILON)
        return (xs);
    //check for intersection with lower cap
    t = (cyl.minimum - r.origin.y) / r.direction.y;
    if(check_cap(r, t, cyl.radius))
    {
        xs.items[xs.count] = ff_intersection(t, cyl_obj);
        xs.count++;
        xs.valid = true;
    }
    //check for intersection with upper cap
    t = (cyl.maximum - r.origin.y) / r.direction.y;
    if(check_cap(r, t, cyl.radius))
    {
        xs.items[xs.count] = ff_intersection(t, cyl_obj);
        xs.count++;
        xs.valid = true;
    }
    return (xs);
}
t_tuple local_normal_at(t_cylinder cyl, t_tuple point)
{
    double dist;

    dist = point.x * point.x + point.z * point.z;
    if (dist < 1)
    {
        if (point.y >= (cyl.maximum - EPSILON))
            return (vector(0, 1, 0));
        else if (point.y <= (cyl.minimum + EPSILON))
            return (vector(0, -1, 0));
    }
    return (local_normal(cyl, point));
}
// in this test i can test the two part(test1&test2) by changing the ray direction and origin
// test1: Ray misses cylinder
// test2: Ray strikes cylinder
//test4&5:Minimum and Maximum Bounds& truncated Cylinders
//test7:Intersecting a Cylinder’s End Caps
//test8:Computing the Normal Vector at the End Caps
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
//     cyl = creat_cylinder(point(0,0,0), vector(1,0,0),1.0, INFINITY);
//     n = local_normal_at(cyl, point(0,2,0.5));
//     printf("Test 3: Normal vector on cylinder surface at point (1,0,0)\n");
//     printf("n = (%.2f, %.2f, %.2f)\n", n.x, n.y, n.z);
// }
// // int main()
// {
//     test3();
//     return(0);
// }
