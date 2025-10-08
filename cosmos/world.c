#include "../core/header.h"

t_world         creat_world(t_object *obj, t_light light, int count)
{
        t_world w;
        int     i;

        w.light = light;
        w.valid = true;
        w.count = count;
        i = 0;
        while(i < count && (i < MAX_OBJECTS))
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
        t_intersections xs;
        t_intersection x[MAX_INTERSECTIONS];
        int     i;
        int     j;
        int     total;

        xs.count = 0;
        xs.valid = false;
        if(!w.valid || !r.valid)
                return (xs);
        i = 0;
        total = 0;
        while(w.valid == true && i < w.count && i < MAX_INTERSECTIONS)
        {
                xs1 = intersect(w.obj[i], r);
                j = 0;
                while(xs1.valid == true && j < xs1.count && j < MAX_INTERSECTIONS)
                {
                        x[total] = xs1.items[j];
                        j++;
                        total++;
                }
                i++;
        }
        xs = ff_intersections(total, x);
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
        if(i.object.type == SPHERE)
                c.material = i.object.shape.sp.material;
        else if (i.object.type == PLANE)
                c.material = i.object.shape.pl.material;
        c.p = position(r, c.t);
        c.eyev = negate(r.direction);
        c.normalv = normal_at(c.obj, c.p); 
        if (dot_product(c.normalv, c.eyev) < 0.0)
        {
                c.inside = true;
                c.normalv = negate(c.normalv);
        }
        else
                c.inside = false;
        c.over_point = adding_tuples(c.p, multiply_scalar(c.normalv, EPSILON));
        c.reflectv = reflect(r.direction, c.normalv);
        return (c);
}

t_color        shade_hit(t_world w, t_comps c, int remaining)
{
        t_color color;
        t_color surface;
        t_color reflected;
        bool shadowed;

	shadowed = is_shadowed(w, c.over_point);
        color = testcolor(0, 0, 0);
        surface = lighting(c.material, w.light, c.over_point, c.eyev, c.normalv, shadowed);
        reflected = reflected_color(w, c, remaining);
        color = addition_color(surface, reflected);
        return (color);
}

t_color color_at(t_world w, t_ray r, int remaining)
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
        col = shade_hit(w, c, remaining);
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

t_camera camera(size_t hsize, size_t vsize, double field_of_view)
{
    t_camera c;
    double half_view;
    double aspect;

    c.hsize = hsize;
    c.vsize = vsize;
    c.field_of_view = field_of_view;
    c.transform_c = identity_matrix();

    half_view = tan(c.field_of_view / 2.0);
    aspect = (double)c.hsize / (double)c.vsize;

    if (aspect >= 1.0)
    {
        // wide canvas
        c.half_width = half_view;
        c.half_height = half_view / aspect;
    }
    else
    {
        // tall canvas
        c.half_width = half_view * aspect;
        c.half_height = half_view;
    }

    c.pixel_size = (c.half_width * 2.0) / (double)c.hsize;
    return c;
}


t_ray ray_for_pixel(t_camera c, double x, double y)
{
    t_ray   r;
    t_tuple origin;
    t_tuple direction;
    double  xoffset;
    double  yoffset;
    double  world_x;
    double  world_y;
    t_tuple pixel;
    t_matrix inv;

    xoffset = (x + 0.5) * c.pixel_size;
    yoffset = (y + 0.5) * c.pixel_size;
    world_x = c.half_width - xoffset;
    world_y = c.half_height - yoffset;
    inv = inverse(c.transform_c);
    pixel = multi_matrix_tuple(inv, point(world_x, world_y, -1));
    origin = multi_matrix_tuple(inv, point(0, 0, 0));
    direction = normalize(subtract_tuples(pixel, origin));
    r = creat_ray(origin, direction);
    return (r);
}


void        render(t_data *data)
{
        t_ray   r;
        t_color clr;
        int     y;
        int     x;

        y = 0;
        while(y < (int)data->camere.vsize)
        {
                x = 0;
                while(x < (int)data->camere.hsize)
                {
                        r = ray_for_pixel(data->camere, (double)x, (double)y);
                        clr = color_at(data->world, r, 4);
                        write_pixel(data->mlxb, x, y, convert_color(clr));
                        x++;
                }
                y++;
        }
}

t_object        creat_obj(t_type type, t_sphere sp)
{
        t_object        obj;

        if(type == SPHERE)
        {
                obj.type = type;
                obj.shape.sp = sp;
        }
        return (obj);
}
