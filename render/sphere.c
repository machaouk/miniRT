#include "../header.h"


t_ray     creat_ray(t_tuple p, t_tuple v)
{
        t_ray     r;

        r.origin = point(p.x, p.y, p.z);
        r.direction = normalize(vector(v.x, v.y, v.z));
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
                printf("Error: ff_intersections count > MAX_INTERSECTIONS\n");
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


t_intersection    hit(t_intersections xs)
{
        t_intersection    i;
        int     j;

        i.valid = false;
        i.t = 0.0;
        if(!xs.valid || xs.count == 0)
                return (i);
        j = 0;
        while(j < xs.count && j < MAX_INTERSECTIONS)
        {
                if(xs.items[j].t > 0)
                        return (xs.items[j]);
                j++;
        }
        return (i);
}


        // r2.origin = multi_matrix_tuple(m, r.origin);
        // /* When transforming a ray by a matrix, do NOT renormalize the direction.
        //    Keep the transformed direction as-is so intersection 't' values remain
        //    consistent between world and object space. */
        // r2.direction = multi_matrix_tuple(m, r.direction);
        // r2.valid = true;

t_ray     transform(t_ray r, t_matrix m)
{
        t_ray     r2;

        r2.origin = multi_matrix_tuple(m, r.origin);
        r2.direction = multi_matrix_tuple(m, r.direction);
        r2.valid = true;
        return (r2);
}
//modified
// <<<<<<< HEAD
// t_sphere creat_sphere(int id)
// {
//     t_sphere s;

//     s.center = point(0,0,0);
//     s.id = id;
//     s.transform_s = identity_matrix();
//     s.valid = true;

//     // Initialize material
//     s.material = material();             // must initialize all fields
//     s.material.color = testcolor(1, 0.2, 1);
//     s.material.pattern.valid = false;    // pattern not used yet
//     s.material.pattern.transform_pat = identity_matrix(); // safe default

//     return s;
// }
// =======



// void   set_transform(t_sphere *s, t_matrix t)
// {
//         s->transform_s = t;
// }