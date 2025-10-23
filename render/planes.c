#include "../header.h"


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
        obj->transform_obj = t;
        if(obj->type == SPHERE)
                obj->shape.sp.transform_s = t;
        else if(obj->type == PLANE)
                obj->shape.pl.transform_p = t;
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
                // inv = inverse(obj.shape.sp.transform_s);
                // local_point = multi_matrix_tuple(inv , p);
                // local_normal = sp_normal_at(obj.shape.sp.transform_s, local_point);
                

                inv = inverse(obj.shape.sp.transform_s);
                /* compute object-space point then object normal directly */
                local_point = multi_matrix_tuple(inv , p);
                local_normal = subtract_tuples(local_point, point(0, 0, 0));
                transp = transposing_matrix(inv);
        }
        else if(obj.type == PLANE)
        {
                inv = inverse(obj.shape.pl.transform_p);
                local_point = multi_matrix_tuple(inv , p);
                local_normal = pl_normal_at();
                transp = transposing_matrix(inv);
        }
        //ask malika
        else if (obj.type == CYLINDER)
        {
                inv = inverse(obj.shape.cyl.transform_c);
                local_point = multi_matrix_tuple(inv , p);
                local_normal = local_normal_at(obj.shape.cyl, local_point);
                transp = transposing_matrix(inv);
        }
        else if (obj.type == CONE)
        {
                inv = inverse(obj.shape.cone.transform_c);
                local_point = multi_matrix_tuple(inv , p);
                local_normal = cone_normal_at(obj.shape.cone, local_point);
                transp = transposing_matrix(inv);
        }
        world_normal = multi_matrix_tuple(transp, local_normal);
        world_normal.w = 0.0;
        return (normalize(world_normal));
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
          