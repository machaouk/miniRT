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
        while((i < (count - 1)) && (i < 1024))
        {
                j = 0;
                while((j < (count - i - 1)) && (j < 1024))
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

        xs.valid = true;
        xs.count = count;
        i = 0;
        while(i < count && (i < 1024))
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
                (*xs).items[0].t = 0;
        }
}
t_ray     creat_r2(t_sphere s, t_ray r)
{
        t_ray     r2;
        t_matrix  m;

        r2.valid = true;
        m.valid = true;
        m = inverse(s.transform_s);
        if(!m.valid)
        {
                r2.valid = false;
                return (r2);
        }
        r2 = transform(r, m);
        if(!r2.valid)
        {
                r2.valid = false;
                return (r2);
        }
        return (r2);
}

void    init_xs(t_intersections *xs, t_ray *r2, t_sphere s, t_ray r)
{
        *r2 = creat_r2(s, r);
        if(!r2->valid)
        {
                xs->valid = false;
                return ;
        }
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

//this will switch to t_object
t_intersections intersect(t_sphere s, t_ray r)
{
    t_intersections xs;
    t_tuple sphere_to_ray;
    t_ray r2;
    double a, b, c;
    double discriminant;

    init_xs(&xs, &r2, s, r);
    if (!xs.valid || !r2.valid)
    {
        xs.valid = false;
        return xs;
    }

    sphere_to_ray = subtract_tuples(r2.origin, s.center);

    a = dot_product(r2.direction, r2.direction);
    b = 2 * dot_product(r2.direction, sphere_to_ray);
    c = dot_product(sphere_to_ray, sphere_to_ray) - 1; // assumes radius = 1

    discriminant = b*b - 4*a*c;

    calculet_discriminat(&xs, a, b, c);

    // Debug prints
    printf("Intersecting ray: origin=(%f,%f,%f) dir=(%f,%f,%f)\n",
        r.origin.x, r.origin.y, r.origin.z,
        r.direction.x, r.direction.y, r.direction.z);
    printf("a=%f b=%f c=%f discriminant=%f\n", a, b, c, discriminant);
    printf("Intersections count = %d\n", xs.count);

    return xs;
}


t_intersection    hit(t_intersections xs)
{
        t_intersection    i;

        i.valid = false;
        i.t = 0.0;
        if(!xs.valid || xs.count == 0)
        {
                i.valid = false;
                return (i);
        }
        if(xs.items[0].t > 0)
                i = xs.items[0];
        else
                i.valid = false;
        if (i.object.type == SPHERE)
        {
            printf("Hit object (SPHERE) id=%d t=%f\n",
                   i.object.shape.sp.id, i.t);
        }
        else
        {
            printf("Hit object type=%d t=%f\n", (int)i.object.type, i.t);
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

// t_sphere  *creat_sphere_alloc(int id)
// {
//         t_sphere  *s;

//         s = ft_malloc(sizeof(t_sphere), 0);
//         if(!s)
//                 return (NULL);
//         s->center = point(0,0,0);
//         s->id = id;
//         s->transform_s = identity_matrix();
//         s->valid = true;
//         s->material = material();
//         s->material.color = testcolor(1, 0.2, 1);
//         return (s);
// }

void   set_transform(t_sphere *s, t_matrix t)
{
        s->transform_s = t;
}
