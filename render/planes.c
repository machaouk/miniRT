#include "../header.h"


// t_object    test_shape(t_type type)
// {
//         t_object obj;

//         if(type == SPHERE)
//         {
//                 obj.type = SPHERE;
//                 obj.shape.sp.transform_s = identity_matrix();
//                 obj.valid = true;
//                 obj.shape.sp.valid = true;
//         }
//         return (obj);
// }

// void        set_transform(t_object *obj, t_matrix t)
// {
//         obj->transform_obj = t;
//         if(obj->type == SPHERE)
//                 obj->shape.sp.transform_s = t;
//         else if(obj->type == PLANE)
//                 obj->shape.pl.transform_p = t;
// }

t_tuple normal_at(t_object obj, t_tuple world_point)
{
    t_tuple local_point;
    t_tuple local_normal;
    t_tuple world_normal;
    t_matrix inv;
    t_matrix transp;

    /* Cas Sphère */
    if (obj.type == SPHERE)
    {
        inv = inverse(obj.shape.sp.transform_s);
        local_point = multi_matrix_tuple(inv, world_point);
        local_normal = subtract_tuples(local_point, point(0, 0, 0));
        transp = transposing_matrix(inv);
    }
    /* Cas Plan */
    else if (obj.type == PLANE)
    {
        inv = inverse(obj.shape.pl.transform_p);
        local_point = multi_matrix_tuple(inv, world_point);
        local_normal = pl_normal_at();
        transp = transposing_matrix(inv);
    }
    /* Cas Cylindre */
    else if (obj.type == CYLINDER)
    {
        inv = inverse(obj.shape.cyl.transform_c);
        local_point = multi_matrix_tuple(inv, world_point);
        local_normal = local_normal_at(obj.shape.cyl, local_point);
        transp = transposing_matrix(inv);
    }
    /* Cas Cône */
    else if (obj.type == CONE)
    {
        inv = inverse(obj.shape.cone.transform_c);
        local_point = multi_matrix_tuple(inv, world_point);
        local_normal = cone_normal_at(obj.shape.cone, local_point);
        transp = transposing_matrix(inv);
    }
    else
        return (vector(0, 0, 0));

    /* Transformer la normale vers l’espace monde */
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
          