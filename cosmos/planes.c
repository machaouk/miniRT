#include "../core/header.h"


t_object    test_shape(t_type type)
{
        t_object obj;

        if(type == SPHERE)
        {
                obj.type = SPHERE;
                obj.shape.sp.transform_s = identity_matrix();
                obj.valid = true;
                obj.shape.sp.valid = true;
        }
        return (obj);
}

void        set_transform(t_object *obj, t_matrix t)
{
        if(obj->type == SPHERE)
                obj->shape.sp.transform_s = t;
        else if(obj->type == PLANE)
                obj->shape.pl.transform_p = t;
}

//abstract_intersect
t_intersections intersect(t_object obj, t_ray r)
{
        t_ray           local_ray;
        t_intersections xs;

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

t_tuple normal_at(t_object obj, t_tuple p)
{
        t_tuple local_point;
        t_tuple local_normal;
        t_tuple world_normal;
        t_matrix        transp;
        t_matrix        inv;

        world_normal = vector(0.0, 0.0, 0.0);
        if(obj.type == SPHERE)
        {
                inv = inverse(obj.shape.sp.transform_s);
                local_point = multi_matrix_tuple(inv , p);
                local_normal = sp_normal_at(obj.shape.sp.transform_s, local_point);
                transp = transposing_matrix(inv);
        }
        else if(obj.type == PLANE)
        {
                inv = inverse(obj.shape.pl.transform_p);
                local_point = multi_matrix_tuple(inv , p);
                local_normal = pl_normal_at();
                transp = transposing_matrix(inv);
        }
        world_normal = multi_matrix_tuple(transp, local_normal);
        world_normal.w = 0.0;
        return (normalize(world_normal));
}

t_plane create_plane(int id)
{
        t_plane pl;

        pl.transform_p = identity_matrix();
        pl.material = material();
        pl.id = id;
        pl.valid = true;
        return (pl);
}

t_object        plane_obj(t_plane pl)
{
        t_object        obj;

        obj.type = PLANE;
        obj.shape.pl = pl;
        obj.valid = true;

        return (obj);
}

t_tuple pl_normal_at(void)
{
        t_tuple         world_normal;

        world_normal = vector(0.0, 1.0, 0.0);
        return (world_normal);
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