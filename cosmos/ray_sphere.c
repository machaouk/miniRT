#include "../core/header.h"


t_ray     creat_ray(t_tuple p, t_tuple v)
{
        t_ray     r;

        r.origin = point(p.x, p.y, p.z);
        r.direction = vector(v.x, v.y, v.z);
        r.valid = true;
        return (r);
}

t_tuple   position(t_ray r, double t)
{
        t_tuple   p;
        t_tuple   m;

        m = multiply_scalar(r.direction, t);
        p = adding_tuples(r.origin, m);
        return (p);
}

t_intersection  ff_intersection(double t, t_object obj)
{
        t_intersection    i;


        i.object = obj;
        i.t = t;
        i.valid = true;
        return (i);
}

t_intersections   sort_intersections(int count, t_intersections xs)
{
        int     j;
        int     i;
        t_intersection  tmp;

        i = 0;

        while((i < (count - 1)))
        {
                j = 0;
                while(j < (count - i - 1))
                {
                        if(xs.items[j].t > xs.items[j + 1].t)
                        {
                                tmp = xs.items[j];
                                xs.items[j] = xs.items[j + 1];
                                xs.items[j + 1] = tmp;
                        }
                        j++;
                }
                i++;
        }
        return (xs);
}

t_intersections   ff_intersections(int count, t_intersection *list)
{
        t_intersections   xs;
        int             i;

        if(count >= MAX_INTERSECTIONS)
        {
                xs.valid = false;
                xs.count = 0;
                return (xs);
        }
        xs.valid = true;
        xs.count = count;
        i = 0;
        while(i < count && (i < MAX_INTERSECTIONS))
        {
                xs.items[i] = list[i];
                i++;
        }
        return (sort_intersections(count, xs));
}

void    calculet_discriminat(t_intersections *xs, double a, double b, double c)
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
// t_ray     creat_r2(t_sphere s, t_ray r)
// {
//         t_ray     r2;
//         t_matrix  m;

//         r2.valid = true;        
//         m.valid = true;
//         m = inverse(s.transform_s);
//         if(!m.valid)
//         {
//                 r2.valid = false;
//                 return (r2);
//         }
//         r2 = transform(r, m);
//         if(!r2.valid)
//         {
//                 r2.valid = false;
//                 return (r2);
//         }
//         return (r2);
// }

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
        calculet_discriminat(&xs, a, b, c);
        return (xs);
}


t_intersection    hit(t_intersections xs)
{
        t_intersection    i;
        int     j;

        i.valid = false;
        i.t = 0.0;
        if(!xs.valid || xs.count == 0)
        {
                i.valid = false;
                return (i);
        }
        j = 0;
        while(j < xs.count && j < MAX_INTERSECTIONS)
        {
                if(xs.items[j].t > 0)
                        return (xs.items[j]);
                j++;
        }
        return (i);
}

t_ray     transform(t_ray r, t_matrix m)
{
        t_ray     r2;

        r2.origin = multi_matrix_tuple(m, r.origin);
        r2.direction = multi_matrix_tuple(m, r.direction);
        r2.valid = true;
        return (r2);
}
//modified
t_sphere  creat_sphere(int id)
{
        t_sphere  s;

        s.center = point(0,0,0);
        s.id = id;
        s.transform_s = identity_matrix();
        s.valid = true;
        s.material = material();
        s.material.color = testcolor(1, 0.2, 1);
        return (s);
}

// void   set_transform(t_sphere *s, t_matrix t)
// {
//         s->transform_s = t;
// }
