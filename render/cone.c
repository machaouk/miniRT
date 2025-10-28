#include "../header.h"
// t_cone creat_cone(t_tuple center, t_tuple direction, double radius, double height)
// {
//     t_cone cone;

//     ft_memset(&cone, 0, sizeof(t_cone));
//     cone.center = center;
//     cone.direction = normalize(direction);
//     cone.radius = radius;
//     cone.height = height;
//     cone.valid = true;
//     cone.transform_c = identity_matrix();
//     cone.minimum = -1;
//     cone.maximum = 1;
//     cone.closed = true; //just for test
//     cone.material = material();             // must initialize all fields
//     cone.material.color = testcolor(1, 0.2, 1);
//     return(cone);
// }
void    init_xs_cone(t_intersections *xs, t_cone cone)
{
        xs->count = 0;
        xs->items[0].t = 0;
        xs->items[1].t = 0;
        xs->items[0].object.type = CONE;
        xs->items[1].object.type = CONE;
        xs->items[0].object.shape.cone = cone;
        xs->items[1].object.shape.cone = cone;
        xs->items[0].valid = true;
        xs->items[1].valid = true;
        xs->valid = true;
}

t_intersections intersect_caps_cone(t_cone cone, t_ray r, t_intersections xs)
{
    t_object cone_obj;
    cone_obj.type = CONE;
    cone_obj.shape.cone = cone;
    double t;
    if(cone.closed == false || fabs(r.direction.y) < EPSILON)
        return (xs);
    //check for intersection with lower cap
    t = (cone.minimum - r.origin.y) / r.direction.y;
    if(check_cap(r, t, cone.radius))
    {
        xs.items[xs.count] = ff_intersection(t, cone_obj);
        xs.count++;
        xs.valid = true;
    }
    //check for intersection with upper cap
    t = (cone.maximum - r.origin.y) / r.direction.y;
    if(check_cap(r, t, cone.radius))
    {
        xs.items[xs.count] = ff_intersection(t, cone_obj);
        xs.count++;
        xs.valid = true;
    }
    return (xs);
}

t_tuple cone_normal_at(t_cone cone, t_tuple point)
{
    (void)cone;
    t_tuple normal;
    t_tuple norm;
    double y;

    y = sqrt(point.x * point.x + point.z * point.z);
    if (point.y > 0)
        y = -y;
    normal = vector(point.x, y, point.z);
    norm = (normal);
    return(norm);
}
// void test1()
// {
//     t_object cyl_obj;
//     cyl_obj.type = CONE;
//     cyl_obj.shape.cone = creat_cone(point(0,0,0), vector(0,1,0),1.0, INFINITY);
//     cyl_obj.shape.cone.closed = true;
//     t_ray ray = creat_ray(point(0,0,-0.25), normalize(vector(0,1,0)));
//     t_intersections xs = intersect(cyl_obj, ray);
//     printf("Test 1: Ray misses cylinder\n");
//     printf("xs.count = %d\n", xs.count);
//     // if (xs.count == 2 && fabs(xs.items[0].t - 5.0) < EPSILON && fabs(xs.items[1].t - 5.0) < EPSILON)
//     printf("t = (%.5f, %.5f)\n", xs.items[0].t, xs.items[1].t);
//     // else
//         // printf("Failed\n");
// }
// void cone_test3()
// {
//     t_cone cone;
//     t_tuple n;

//     cone = creat_cone(point(0,0,0), vector(1,0,0),1.0, INFINITY);
//     n = cone_normal_at(cone, point(-1,-1,0));
//     // printf("Test 3: Normal vector on cone surface at point (1,0,0)\n");
//     printf("n = (%.2f, %.2f, %.2f)\n", n.x, n.y, n.z);
// }
// int main()
// {
//     cone_test3();
//     return(0);
// }