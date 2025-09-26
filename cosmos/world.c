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

        w.light = point_light(point(-10, 10, -10), testcolor(1, 1, 1));
        w.count = 2;
        w.valid = true;
        s1 = creat_sphere(1);
        s2 = creat_sphere(2);
        s1.material.color = testcolor(0.8, 1.0, 0.6);
        s1.material.diffuse = 0.7;
        s1.material.specular = 0.2;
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

// comps.t → the distance along the ray where the hit happened.
// comps.object → which object was hit.
// comps.point → the actual 3D point in space where the ray hit.
// comps.eyev → the direction back to the eye (camera), basically -ray.direction.
// comps.normalv → the surface normal of the object at that point (which way the surface is facing).
// comps.inside → a flag saying whether the hit is from inside the object.
t_comps prepare_computations(t_intersection i, t_ray r)
{
        t_comps c;

        c.t = i.t;
        c.obj = i.object;
        c.p = position(r, c.t);
        c.eyev = negate(r.direction);
        c.normalv = normal_at(c.obj, c.p);
        if (dot_product(c.normalv, c.eyev) < 0)
        {
                c.inside = true;
                c.normalv = negate(c.normalv);
        }
        else
                c.inside = false;
        return (c);
}

//for this works only for sphere
//terates over all of the light sources, calling lighting() for each one and adding the colors together.
t_color        shade_hit(t_world w, t_comps c)
{
        t_color color;

        color = testcolor(0, 0, 0);
        if(c.obj.type == SPHERE)
        {
                color = lighting(c.obj.shape.sp.material, w.light, c.p, c.eyev, c.normalv);
        }
        return (color);
}

t_color color_at(t_world w, t_ray r)
{
        t_color         col;
        t_intersections xs;
        t_intersection  i;
        t_comps         c;

        col = testcolor(0, 0, 0);
        xs = intersect_world(w, r);
        i = hit(xs);
        if(!i.valid)
                return (col);
        c = prepare_computations(i, r);
        col = shade_hit(w, c);
        return (col);
}


// from → where the camera is (your eye position).
// to → what the camera is looking at (the target point).
// up → which way is "up" for the camera (think about tilting your head).
t_matrix        view_transform(t_tuple from, t_tuple to, t_tuple up)
{
        t_tuple forward;
        t_tuple upn;
        t_tuple left;
        t_tuple true_up;
        t_matrix        orientation;
        t_matrix        t;
        t_matrix        v;

        forward = normalize(subtract_tuples(to, from));
        upn = normalize(up);
        left = cross(forward, upn);
        true_up = cross(left, forward);
        orientation = create_matrix(4, 4);
        orientation.array[0][0] = left.x;
        orientation.array[0][1] = left.y;
        orientation.array[0][2] = left.z;
        orientation.array[1][0] = true_up.x;
        orientation.array[1][1] = true_up.y; 
        orientation.array[1][2] = true_up.z;
        orientation.array[2][0] = -forward.x;
        orientation.array[2][1] = -forward.y;
        orientation.array[2][2] = -forward.z;
        orientation.array[3][3] = 1.0;
        t = translation(-from.x, -from.y, -from.z);
        v = multiplying_matrix(orientation, t);
        return (v);
}

t_matrix         default_view_tranform(void)
{
        t_matrix        v;
        t_tuple         from;
        t_tuple         to;
        t_tuple         up;

        from = point(0, 0, 0);
        to = point(0, 0, -1);
        up = vector(0, 1, 0);
        v = view_transform(from, to, up);
        return (v);
}

t_camera        camera(size_t hsize, size_t vsize, double field_of_view)
{
        t_camera        c;

        c.hsize = hsize;
        c.vsize = vsize;
        c.field_of_view = field_of_view;
        c.tarnsform_c = identity_matrix();
        return (c);
}
