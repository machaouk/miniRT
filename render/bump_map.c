#include "../header.h"


// t_uv    spherical_map(t_comps c)
// {
//         t_uv    uv;
//         double  theta;
//         double  phi;
//         // t_tuple vec;
//         // double  radius;
//         double  raw_u;
//         t_tuple p_obj;
//                 // convert world hit point to object-local coordinates
//                 // If we convert the hit point into object-space we must use object-space
//                 // math when computing UVs (in object-space the sphere has radius 1
//                 // when the sphere transform contains the scaling). Use the object's
//                 // transform_obj (set at creation) to map into object space.
//                 p_obj = multi_matrix_tuple(inverse(c.obj.transform_obj), c.p);
//                 theta = atan2(p_obj.z, p_obj.x);
//                 // In object space the unit sphere radius is 1.0, so use p_obj.y directly.
//                 phi = acos(p_obj.y);
//         raw_u = theta / (2 * M_PI);
//                 uv.u = 1 - (raw_u + 0.5);
//                 uv.v = 1 - phi / M_PI;
//                 // Ensure uv values are within [0,1] by wrapping fractional parts.
//                 uv.u = uv.u - floor(uv.u);
//                 uv.v = uv.v - floor(uv.v);
//         return (uv);
// }

t_uv    spherical_map(t_comps c)
{
        t_uv    uv;
        double  theta;
        double  phi;
        // t_tuple vec;
        // double  radius;
        double  raw_u;
        t_tuple p_obj;
        // convert world hit point to object-local coordinates
        // p_obj = multi_matrix_tuple(inverse(c.obj.transform_obj), c.p);
        p_obj = multi_matrix_tuple(inverse(c.obj.shape.sp.transform_s), c.p);
        // p_obj = subtract_tuples(c.p, c.obj.shape.sp.center);
        theta = atan2(p_obj.z, p_obj.x);
        // vec = vector(p.x, p.y, p.z);
        // radius = magnitude(vec);
        // phi =  acos(p_obj.y / c.obj.shape.sp.radius);
        phi =  acos(p_obj.y);
        raw_u = theta / (2 * M_PI);
        uv.u = 1 - (raw_u + 0.5);
        uv.v = 1 - phi / M_PI;
        uv.u = uv.u - floor(uv.u);
        uv.v = uv.v - floor(uv.v);
        return (uv);
}


t_uv    planar_map(t_tuple p)
{
        t_uv    uv;

        uv.u = fmod(p.x, 1);
        uv.v = fmod(p.z, 1);
        return (uv);
}

t_uv    cylindrical_map(t_tuple p)
{
        t_uv    uv;
        double  theta;
        double  raw_u;

        theta = atan2(p.x, p.z);
        raw_u = theta / (2 * M_PI);
        uv.u = 1 - (raw_u + 0.5);
        uv.v = fmod(p.y, 1);
        return (uv);
}


// t_tuple rgb_to_normal(t_color c)
// {
//         t_tuple n;

//         n.x = c.red * 2 - 1;
//         n.y = c.green * 2 - 1;
//         n.z = c.blue * 2 - 1;
//         n = normalize(n);
//         return (n);
// }

t_color rgb_to_unit(t_color c)
{
        t_color out;
        out.red = c.red / 255.0;
        out.green = c.green / 255.0;
        out.blue = c.blue / 255.0;
        return (out);
}

t_tuple rgb_to_normal(t_color c) {
    t_tuple n;
    n.x = (c.red / 255.0) * 2 - 1;
    n.y = (c.green / 255.0) * 2 - 1;
    n.z = (c.blue / 255.0) * 2 - 1;
    n = normalize(n);
    return n;
}

t_uv    compute_uv(t_comps c)
{
        t_uv    uv;

        if(c.obj.type == SPHERE)
                uv = spherical_map(c);
        else if(c.obj.type == CYLINDER)
                uv = cylindrical_map(c.p);
        else if(c.obj.type == PLANE)
                uv = planar_map(c.p);
        return (uv);
}

t_tuple         tangent_to_world(t_tuple t, t_tuple b, t_tuple map_normal, t_tuple n)
{
        t_tuple world_normal;
        t_tuple wx;
        t_tuple wy;
        t_tuple wz;

        wx = multiply_scalar(t, map_normal.x);
        wy = multiply_scalar(b, map_normal.y);
        wz = multiply_scalar(n, map_normal.z);
        world_normal = adding_tuples(adding_tuples(wx, wy), wz);
        world_normal = normalize(world_normal);
        return (world_normal);
}

void    compute_tangentSpace(t_comps c, t_uv uv, t_tuple *t, t_tuple *b)
{
        double          phi;
        t_tuple         axis;
        t_tuple         reference;

        if(c.obj.type == SPHERE)
        {
                phi = 2 * M_PI * uv.u;         // angle around Y axis (longitude)
                *t = normalize(vector(-sin(phi), 0, cos(phi))); // tangent along increasing φ
                *b = normalize(cross(c.normalv, *t));
        }
        else if(c.obj.type == CYLINDER)
        {
                axis = normalize(c.obj.shape.cyl.direction);
                *t = normalize(cross(axis, c.normalv));
                *b = axis; 
        }
        else if(c.obj.type == PLANE)
        {
                reference = vector(0,1,0);
                if(fabs(dot_product(c.normalv, reference)) > 0.999)
                        reference = vector(0, 0, 1);
                *t = normalize(cross(reference, c.normalv));
                *b = normalize(cross(c.normalv, *t));
        }
}


bool       load_images(t_data *d, t_texture *img, char *file_name)
{

        img->img = mlx_xpm_file_to_image(d->mlxb.mlx, file_name, &img->width, &img->height);
        if(!img->img)
                return (print_error("faild to load image\n"), false);
        img->addr = mlx_get_data_addr(img->img, &img->bpp, &img->line_len, &img->endian);
        if(!img->addr)
                return (print_error("faild to get image addr\n"), false);
        return (true);
}

// t_color sample_normal_map(t_uv uv, t_texture img)
// {
//         t_color color;
//         int     pixel;
//         int     x;
//         int     y;

//         // Wrap UVs into [0,1)
//         double uu = uv.u - floor(uv.u);
//         double vv = uv.v - floor(uv.v);
//         x = (int)(uu * (img.width - 1));
//         y = (int)((1 - vv) * (img.height - 1));

//         // Clamp coordinates for safety
//         if (x < 0) x = 0;
//         if (y < 0) y = 0;
//         if (x >= img.width) x = img.width - 1;
//         if (y >= img.height) y = img.height - 1;

//         pixel = *(int *)(img.addr + (y * img.line_len + x * (img.bpp / 8)));
//         // Return normalized color in [0,255] here; caller can convert to [0,1]
//         color.red = (pixel >> 16) & 0xFF;
//         color.green = (pixel >> 8) & 0xFF;
//         color.blue = pixel & 0xFF;
//         return (color);
// }

t_color sample_normal_map(t_uv uv, t_texture img)
{
        t_color color;
        int     pixel;
        int     x;
        int     y;

        double uu = uv.u - floor(uv.u);
        double vv = uv.v - floor(uv.v);
        x = (int)(uu * (img.width - 1));
        y = (int)((1 - vv) * (img.height - 1));
        if (x < 0) x = 0;
        if (y < 0) y = 0;
        if (x >= img.width) x = img.width - 1;
        if (y >= img.height) y = img.height - 1;        
        pixel = *(int *)(img.addr + (y * img.line_len + x * (img.bpp / 8)));
        color.red = (pixel >> 16) & 0xFF;
        color.green = (pixel >> 8) & 0xFF;
        color.blue = pixel & 0xFF;
        return (color);
}


        // sampled_unit = rgb_to_unit(color);
        // c.material.color = sampled_unit;

t_tuple         transform_normal(t_data *d, t_comps *c)
{
        t_color         color;
        t_tuple         map_normal;
        t_uv            uv;
        t_tuple         t;
        t_tuple         b;

        uv = compute_uv(*c);
        compute_tangentSpace(*c, uv, &t, &b);
        t = multi_matrix_tuple(c->obj.transform_obj, vector(t.x, t.y, t.z));
        b = multi_matrix_tuple(c->obj.transform_obj, vector(b.x, b.y, b.z));
        t = normalize(t);
        b = normalize(b);

        color = sample_normal_map(uv, d->bump_img);
        //     t_color sampled_unit = rgb_to_unit(color);
        //     c->material.color = sampled_unit;
        
        // if(c.obj.type == SPHERE)
        //         c.obj.shape.sp.material.color = color;
        map_normal = rgb_to_normal(color);
        return (tangent_to_world(t, b, map_normal, c->normalv));
}



// t_uv    spherical_map(t_comps c)
// {
//         t_uv    uv;
//         double  theta;
//         double  phi;
//         // t_tuple vec;
//         // double  radius;
//         double  raw_u;
//         t_tuple p_obj;
//                 // convert world hit point to object-local coordinates
//                 // If we convert the hit point into object-space we must use object-space
//                 // math when computing UVs (in object-space the sphere has radius 1
//                 // when the sphere transform contains the scaling). Use the object's
//                 // transform_obj (set at creation) to map into object space.
//                 p_obj = multi_matrix_tuple(inverse(c.obj.transform_obj), c.p);
//                 theta = atan2(p_obj.z, p_obj.x);
//                 // In object space the unit sphere radius is 1.0, so use p_obj.y directly.
//                 phi = acos(p_obj.y);
//         raw_u = theta / (2 * M_PI);
//                 uv.u = 1 - (raw_u + 0.5);
//                 uv.v = 1 - phi / M_PI;
//                 // Ensure uv values are within [0,1] by wrapping fractional parts.
//                 uv.u = uv.u - floor(uv.u);
//                 uv.v = uv.v - floor(uv.v);
//         return (uv);
// }


// t_uv    planar_map(t_tuple p)
// {
//         t_uv    uv;

//         uv.u = fmod(p.x, 1);
//         uv.v = fmod(p.z, 1);
//         return (uv);
// }

// t_uv    cylindrical_map(t_tuple p)
// {
//         t_uv    uv;
//         double  theta;
//         double  raw_u;

//         theta = atan2(p.x, p.z);
//         raw_u = theta / (2 * M_PI);
//         uv.u = 1 - (raw_u + 0.5);
//         uv.v = fmod(p.y, 1);
//         return (uv);
// }


// // t_tuple rgb_to_normal(t_color c)
// // {
// //         t_tuple n;

// //         n.x = c.red * 2 - 1;
// //         n.y = c.green * 2 - 1;
// //         n.z = c.blue * 2 - 1;
// //         n = normalize(n);
// //         return (n);
// // }


// t_tuple rgb_to_normal(t_color c) {
//     t_tuple n;
//     n.x = (c.red / 255.0) * 2 - 1;
//     n.y = (c.green / 255.0) * 2 - 1;
//     n.z = (c.blue / 255.0) * 2 - 1;
//     n = normalize(n);
//     return n;
// }

// t_color rgb_to_unit(t_color c)
// {
//         t_color out;
//         out.red = c.red / 255.0;
//         out.green = c.green / 255.0;
//         out.blue = c.blue / 255.0;
//         return (out);
// }

// t_uv    compute_uv(t_comps c)
// {
//         t_uv    uv;

//         if(c.obj.type == SPHERE)
//                 uv = spherical_map(c);
//         else if(c.obj.type == CYLINDER)
//                 uv = cylindrical_map(c.p);
//         else if(c.obj.type == PLANE)
//                 uv = planar_map(c.p);
//         return (uv);
// }

// t_tuple         tangent_to_world(t_tuple t, t_tuple b, t_tuple map_normal, t_tuple n)
// {
//         t_tuple world_normal;
//         t_tuple wx;
//         t_tuple wy;
//         t_tuple wz;

//         wx = multiply_scalar(t, map_normal.x);
//         wy = multiply_scalar(b, map_normal.y);
//         wz = multiply_scalar(n, map_normal.z);
//         world_normal = adding_tuples(adding_tuples(wx, wy), wz);
//         world_normal = normalize(world_normal);
//         return (world_normal);
// }

// void    compute_tangentSpace(t_comps c, t_uv uv, t_tuple *t, t_tuple *b)
// {
//         double          phi;
//         t_tuple         axis;
//         t_tuple         reference;

//         if(c.obj.type == SPHERE)
//         {
//                 phi = 2 * M_PI * uv.u;         // angle around Y axis (longitude)
//                 *t = normalize(vector(-sin(phi), 0, cos(phi))); // tangent along increasing φ
//                 *b = normalize(cross(c.normalv, *t));
//         }
//         else if(c.obj.type == CYLINDER)
//         {
//                 axis = normalize(c.obj.shape.cyl.direction);
//                 *t = normalize(cross(axis, c.normalv));
//                 *b = axis; 
//         }
//         else if(c.obj.type == PLANE)
//         {
//                 reference = vector(0,1,0);
//                 if(fabs(dot_product(c.normalv, reference)) > 0.999)
//                         reference = vector(0, 0, 1);
//                 *t = normalize(cross(reference, c.normalv));
//                 *b = normalize(cross(c.normalv, *t));
//         }
// }


// bool       load_images(t_data *d, char *file_name)
// {

//         d->img.img = mlx_xpm_file_to_image(d->mlxb.mlx, file_name, &d->img.width, &d->img.height);
//         if(!d->img.img)
//                 return (print_error("faild to load image\n"), false);
//         d->img.addr = mlx_get_data_addr(d->img.img, &d->img.bpp, &d->img.line_len, &d->img.endian);
//         if(!d->img.addr)
//                 return (print_error("faild to get image addr\n"), false);
//         return (true);
// }

// t_color sample_normal_map(t_uv uv, t_texture img)
// {
//         t_color color;
//         int     pixel;
//         int     x;
//         int     y;

//         // Wrap UVs into [0,1)
//         double uu = uv.u - floor(uv.u);
//         double vv = uv.v - floor(uv.v);
//         x = (int)(uu * (img.width - 1));
//         y = (int)((1 - vv) * (img.height - 1));

//         // Clamp coordinates for safety
//         if (x < 0) x = 0;
//         if (y < 0) y = 0;
//         if (x >= img.width) x = img.width - 1;
//         if (y >= img.height) y = img.height - 1;

//         pixel = *(int *)(img.addr + (y * img.line_len + x * (img.bpp / 8)));
//         // Return normalized color in [0,255] here; caller can convert to [0,1]
//         color.red = (pixel >> 16) & 0xFF;
//         color.green = (pixel >> 8) & 0xFF;
//         color.blue = pixel & 0xFF;
//         return (color);
// }



// t_tuple         transform_normal(t_data *d, t_comps c)
// {
//         t_color         color;
//         t_tuple         map_normal;
//         t_uv            uv;
//         t_tuple         t;
//         t_tuple         b;

//         uv = compute_uv(c);
//         compute_tangentSpace(c, uv, &t, &b);
//         color = sample_normal_map(uv, d->img);
//         map_normal = rgb_to_normal(color);
//         return (tangent_to_world(t, b, map_normal, c.normalv));
// }
