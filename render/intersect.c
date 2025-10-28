#include "../header.h"

t_intersections intersect_world(t_world w, t_ray r)
{
        t_intersections xs1;
        t_intersections xs;
        t_intersection x[MAX_INTERSECTIONS];
        int     i;
        int     j;
        int     total;

        xs.count = 0;
        xs.valid = false;
        if(!w.valid || !r.valid)
                return (xs);
        i = 0;
        total = 0;
        while(i < w.count && i < MAX_INTERSECTIONS)
        {
                xs1 = intersect(w.obj[i], r);
                j = 0;
                while(xs1.valid == true && j < xs1.count 
                        && j < MAX_INTERSECTIONS && total < MAX_INTERSECTIONS)
                {
                        x[total] = xs1.items[j];
                        j++;
                        total++;
                }
                i++;
        }
        xs = ff_intersections(total, x);
        return (xs);
}

// ...existing code...
t_intersections intersect(t_object obj, t_ray r)
{
    t_ray           local_ray;
    t_intersections xs;

    xs.valid = false;
    xs.count = 0;

    if (obj.type == SPHERE)
    {
        local_ray = transform(r, inverse(obj.shape.sp.transform_s));
        xs = sp_intersect(obj.shape.sp, local_ray);
    }
    else if (obj.type == PLANE)
    {
        local_ray = transform(r, inverse(obj.shape.pl.transform_p));
        xs = pl_intersect(obj.shape.pl, local_ray);
    }
    else if (obj.type == CYLINDER)
    {
        /* transform ray into cylinder (object) space, test side, then caps */
        local_ray = transform(r, inverse(obj.shape.cyl.transform_c));
        xs = cyl_intersect(obj.shape.cyl, local_ray);
        if (obj.shape.cyl.closed)
            xs = intersect_caps(obj.shape.cyl, local_ray, xs);
        if (xs.count > 0)
            xs = ff_intersections(xs.count, xs.items); /* sort & normalize */
    }
    else if (obj.type == CONE)
    {
        local_ray = transform(r, inverse(obj.shape.cone.transform_c));
        xs = cone_intersect(obj.shape.cone, local_ray);
        /* cone_intersect already invokes its cap tests; ensure sorted */
        if (xs.count > 0)
            xs = ff_intersections(xs.count, xs.items);
    }
    else
    {
        xs.valid = false;
        xs.count = 0;
        return (xs);
    }
    return (xs);
}
// ...existing code...

void    calculate_discriminant(t_intersections *xs, double a, double b, double c)
{
        double          discriminat;

        discriminat = pow(b, 2) - (4 * a * c);
        if(discriminat > 0)
        {
                xs->count = 2;
                (*xs).items[0].t = (-b - sqrt(discriminat)) / (2 * a);
                (*xs).items[1].t = (-b + sqrt(discriminat)) / (2 * a);
        }
        else if(scalars_equal(discriminat, 0.0))
        {
                xs->count = 2;
                (*xs).items[0].t = (-b - sqrt(discriminat)) / (2 * a);
                (*xs).items[1].t = (-b - sqrt(discriminat)) / (2 * a);
        }
        else
        {
                xs->count = 0;
                // xs->items[0].valid = false;
                // xs->items[1].valid = false;
                // xs->valid = false;
        }
}

void    init_xs(t_intersections *xs, t_sphere s)
{
        xs->count = 0;
        xs->items[0].t = 0;
        xs->items[1].t = 0;
        xs->items[0].object.type = SPHERE;
        xs->items[1].object.type = SPHERE;
        xs->items[0].object.shape.sp = s;
        xs->items[1].object.shape.sp = s;
        xs->items[0].valid = true;
        xs->items[1].valid = true;
        xs->valid = true;
}

t_intersections        sp_intersect(t_sphere s, t_ray r)
{
        t_intersections xs;
        t_tuple sphere_to_ray;
        double a, b, c;

        init_xs(&xs, s);
        if(!r.valid)
        {
                xs.valid = false;
                xs.items[0].valid = false;
                xs.items[1].valid = false;
                return (xs);
        }
        sphere_to_ray = subtract_tuples(r.origin, point(0,0,0));
        a = dot_product(r.direction, r.direction);
        b = 2 *(dot_product(r.direction, sphere_to_ray));
        c = dot_product(sphere_to_ray, sphere_to_ray) - 1;
        // c = dot_product(sphere_to_ray, sphere_to_ray) - (s.radius * s.radius);
        calculate_discriminant(&xs, a, b, c);
        return (xs);
}

t_intersections pl_intersect(t_plane pl, t_ray r)
{
        t_intersections xs;
        double          t;

        xs.count = 0;
        xs.valid = false;
        if(fabs(r.direction.y) < EPSILON)
                return (xs);
        t = -(r.origin.y) / r.direction.y;
        if(t < EPSILON)
                return (xs);
        xs.items[0] = ff_intersection(t, plane_obj(pl));
        xs.count = 1;
        xs.valid = true;
        return (xs);
}

void    init_xs_cyl(t_intersections *xs, t_cylinder cyl)
{
        xs->count = 0;
        xs->items[0].t = 0;
        xs->items[1].t = 0;
        xs->items[0].object.type = CYLINDER;
        xs->items[1].object.type = CYLINDER;
        xs->items[0].object.shape.cyl = cyl;
        xs->items[1].object.shape.cyl = cyl;
        xs->items[0].valid = true;
        xs->items[1].valid = true;
        xs->valid = true;
}
t_intersections        cyl_intersect(t_cylinder cyl, t_ray r)
{
        t_intersections xs;
        double a, b, c, y1, y2;

        init_xs_cyl(&xs, cyl);
        if(!r.valid)
        {
                xs.valid = false;
                xs.items[0].valid = false;
                xs.items[1].valid = false;
                return (xs);
        }
        a = pow(r.direction.x, 2) + pow(r.direction.z, 2);
        if(fabs(a) < EPSILON)
        {
                xs.count = 0;
                xs.valid = false;
                xs.items[0].valid = false;
                xs.items[1].valid = false;
                return(intersect_caps(cyl, r, xs));
        }
        b = 2 * r.origin.x * r.direction.x + 2 * r.origin.z * r.direction.z;
        c = pow(r.origin.x, 2) + pow(r.origin.z, 2) - 1;
        // if(fabs(a) >= EPSILON)
        calculate_discriminant(&xs, a, b, c);
        if (xs.count == 0)
        {
                xs.count = 0;
                xs.valid = false;
                xs.items[0].valid = false;
                xs.items[1].valid = false;
                return(intersect_caps(cyl, r, xs));
        }
        if(xs.count > 0)
        {
                if (xs.items[0].t > xs.items[1].t)
                {
                        t_intersection temp = xs.items[0];
                        xs.items[0] = xs.items[1];
                        xs.items[1] = temp;
                }
                y1 = r.origin.y + xs.items[0].t * r.direction.y;
                if (y1 >= cyl.maximum || y1 <= cyl.minimum)
                {
                        xs.items[0].valid = false;
                        xs.count--;
                }
                y2 = r.origin.y + xs.items[1].t * r.direction.y;
                if (y2 >= cyl.maximum || y2 <= cyl.minimum)
                {
                        xs.items[1].valid = false;
                        xs.count--;
                }
                // printf("y1= %.2f, y2= %.2f\n", y1, y2);
                 if (xs.count == 0)
                         xs.valid = false;
        }
        if(cyl.closed)
                xs = intersect_caps(cyl, r, xs);
        return (xs);
}

t_intersections        cone_intersect(t_cone cone, t_ray r)
{
        t_intersections xs;
        double a, b, c, y1, y2;

        init_xs_cone(&xs, cone);
        if(!r.valid)
        {
                xs.valid = false;
                xs.items[0].valid = false;
                xs.items[1].valid = false;
                return (xs);
        }
        a = pow(r.direction.x, 2) - pow(r.direction.y, 2) + pow(r.direction.z, 2);
        // if(fabs(a) < EPSILON)
        // {
        //         xs.count = 0;
        //         xs.valid = false;
        //         xs.items[0].valid = false;
        //         xs.items[1].valid = false;
        //         return (xs);
        // }
        b = 2 * r.origin.x * r.direction.x - 2 * r.origin.y * r.direction.y + 2 * r.origin.z * r.direction.z;
        c = pow(r.origin.x, 2) - pow(r.origin.y, 2) + pow(r.origin.z, 2);
        if(fabs(a) >= EPSILON)
                calculate_discriminant(&xs, a, b, c);
        if(xs.count > 0)
        {
                if (xs.items[0].t > xs.items[1].t)
                {
                        t_intersection temp = xs.items[0];
                        xs.items[0] = xs.items[1];
                        xs.items[1] = temp;
                }
                y1 = r.origin.y + xs.items[0].t * r.direction.y;
                if (y1 >= cone.maximum || y1 <= cone.minimum)
                {
                        xs.items[0].valid = false;
                        xs.count--;
                }
                y2 = r.origin.y + xs.items[1].t * r.direction.y;
                if (y2 >= cone.maximum || y2 <= cone.minimum)
                {
                        xs.items[1].valid = false;
                        xs.count--;
                }
                // printf("y1= %.2f, y2= %.2f\n", y1, y2);
                if (xs.count == 0)
                        xs.valid = false;
        }
        if(cone.closed)
                xs = intersect_caps_cone(cone, r, xs);
        return (xs);
}
