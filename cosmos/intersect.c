#include "../core/header.h"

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

t_intersections intersect(t_object obj, t_ray r)
{
        t_ray           local_ray;
        t_intersections xs;

        xs.valid = false;
        xs.count = 0;
        if(obj.type == SPHERE)
        {
                local_ray = transform(r, inverse(obj.shape.sp.transform_s));
                xs = sp_intersect(obj.shape.sp, local_ray);
        }
        else if(obj.type == PLANE)
        {
                local_ray = transform(r, inverse(obj.shape.pl.transform_p));
                xs = pl_intersect(obj.shape.pl, local_ray);
        }
        return (xs);
}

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
                xs->items[0].valid = false;
                xs->items[1].valid = false;
                xs->valid = false;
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
        sphere_to_ray = subtract_tuples(r.origin, s.center);
        a = dot_product(r.direction, r.direction);
        b = 2 *(dot_product(r.direction, sphere_to_ray));
        c = dot_product(sphere_to_ray, sphere_to_ray) - 1;//This assumes sphere has radius 1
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
