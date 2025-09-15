#include "../core/header.h"


ray     *creat_ray(Tuple p, Tuple v)
{
        ray     *r;

        r = malloc(sizeof(ray));
        if(!r)
                return (NULL);
        r->origin = point(p.x, p.y, p.z);
        r->direction = vector(v.x, v.y, v.z);
        return (r);
}

Tuple   position(ray r, double t)
{
        Tuple   p;
        Tuple   m;

        m = multiply_scalar(r.direction, t);
        p = adding_tuples(r.origin, m);
        return (p);
}

intersection    *ff_intersection(double t, sphere *obj)
{
        intersection    *i;

        i = malloc(sizeof(intersection));
        if(!i)
                return (NULL);
        i->object = obj;
        i->t = t;
        return (i);
}

intersections   *ff_intersections(int count, intersection *list)
{
        intersections   *xs;
        int             i;

        xs = malloc(sizeof(intersections));
        if(!xs)
                return (NULL);
        xs->items = calloc(count, sizeof(intersection));
        if(!xs->items)
                return(NULL);
        xs->count = count;
        i = 0;
        while(i < count)
        {
                xs->items[i].object = list[i].object;
                xs->items[i].t = list[i].t;
                i++;
        }
        return (xs);
}

void    calculet_discriminat(intersections *xs, double a, double b, double c)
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
                (*xs).items[0].t = 0;
        }
}

intersections        *intersect(sphere *s, ray r)
{
        intersections   *xs;
        Tuple           sphere_to_ray;
        double          a;
        double          b;
        double          c;

        xs = malloc(sizeof(intersections));
        if(!xs)
                return (NULL);
        xs->items = calloc(2, sizeof(intersection));
        if(!xs->items)
                return (NULL);
        xs->count = 0;
        (*xs).items[0].t = 0;
        (*xs).items[1].t = 0;
        (*xs).items[0].object = s;
        (*xs).items[1].object = s;
        
        sphere_to_ray = subtract_tuples(r.origin, (*s).center);
        a = dot_product(r.direction, r.direction);
        b = 2 *(dot_product(r.direction, sphere_to_ray));
        c = dot_product(sphere_to_ray, sphere_to_ray) - 1;
        calculet_discriminat(xs, a, b, c);
        return (xs);
}

intersection    *hit(intersections *xs)
{
        intersection    *i;
        double          min;
        int             j;

        if(!xs || !xs->items)
                return (NULL);
        i = NULL;
        j = 0;
        while(j < xs->count)
        {
                min = xs->items[j].t;
                if(min > 0 && (!i || min < i->t))
                {
                        if(i)
                                free(i);
                        i = ff_intersection(min, xs->items[j].object);
                }
                j++;
        }
        return (i);
}

ray     *transform(ray r, Matrix m)
{
        ray     *r2;

        (void)m;
        r2 = malloc(sizeof(ray));
        if(!r2)
                return (NULL);
        r2->direction = multiply_matrix_tuple(m, r.direction);
        r2->origin = multiply_matrix_tuple(m, r.origin);
        
        return (r2);
}