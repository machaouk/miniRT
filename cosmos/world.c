#include "../core/header.h"

t_world         creat_world(t_object *obj, t_light light, int count)
{
        t_world w;
        int     i;

        w.light = light;
        w.valid = true;
        w.count = count;
        i = 0;
        while(i < count && (i < 1024))
        {
                w.obj[i] = obj[i];
                i++;
        }
        return (w);
}

//allocate for world.obj.obj
t_world         default_world(void)
{
        t_world         w;
        t_sphere        s1;
        t_sphere        s2;
        t_material      m;

        w.light = point_light(point(-10, 10, -10), testcolor(1, 1, 1));
        w.count = 2;
        w.valid = true;
        m = material();
        m.color = testcolor(0.8, 1.0, 0.6);
        m.diffuse = 0.7;
        m.specular = 0.2;
        s1 = creat_sphere(1);
        s2 = creat_sphere(2);
        s1.material = m;
        s2.transform_s = scaling(0.5, 0.5, 0.5);
        w.obj[0].type = SPHERE;
        w.obj[1].type = SPHERE;
        w.obj[0].shape.sp = s1;
        w.obj[1].shape.sp = s2;
        return (w);
}

t_intersections intersect_world(t_world w, t_ray r)
{
        t_intersections xs1;
        t_intersections xs2;
        t_intersections xs;
        t_intersection x[2];

        if(w.obj[0].type == SPHERE)
                xs1 = intersect(w.obj[0].shape.sp, r);
        if(w.obj[1].type == SPHERE)
                xs2 = intersect(w.obj[1].shape.sp, r);
        x[0] = xs1.items[0];
        x[1] = xs1.items[1];
        x[2] = xs2.items[0];
        x[3] = xs2.items[1];
        xs = ff_intersections(4, x);
        return (xs);
}

t_comps prepare_computations(t_intersection i, t_ray r)
{
        t_comps c;

        c.t = i.t;
        c.obj = i.object;
        c.p = position(r, c.t);
        c.eyev = negate(r.direction);
        // c.normalv = normal_at(c.object, c.point);
        return (c);
}