#include "../header.h"
t_world         creat_world(t_object *obj, t_light light, int count)
{
        t_world w;
        int     i;

        w.light[0] = light;
        w.valid = true;
        w.light_count = 1;
        w.count = count;
        i = 0;
        while(i < count && (i < MAX_OBJECTS))
        {
                w.obj[i] = obj[i];
                i++;
        }
        return (w);
}

void    past_somps(t_object obj, t_comps *c)
{
        if(obj.type == SPHERE)
        {
                c->material = obj.shape.sp.material;
                c->bump_img = obj.shape.sp.bump_img;
                c->img = obj.shape.sp.img;
        }
        else if(obj.type == PLANE)
        {
                c->material = obj.shape.pl.material;
                c->bump_img = obj.shape.pl.bump_img;
                c->img = obj.shape.pl.img;
        }
        else if(obj.type == CYLINDER)
        {
                c->material = obj.shape.cyl.material;
                c->bump_img = obj.shape.cyl.bump_img;
                c->img = obj.shape.cyl.img;
        }
        else if (obj.type == CONE)
        {
                c->material = obj.shape.cone.material;
                c->bump_img = obj.shape.cone.bump_img;
                c->img = obj.shape.cone.img;
        }
}

t_comps prepare_computations(t_intersection i, t_ray r)
{
    t_comps c;

    c.t = i.t;
    c.obj = i.object;
    past_somps(i.object, &c);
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

void    bump_map(t_comps *c)
{
        if(c->bump_img.img)
                c->normalv = transform_normal(c);  
        if (c->img.img)
        {
            t_uv uv = compute_uv(*c);
            t_color sampled = sample_normal_map(uv, c->img);
            t_color sampled_unit = rgb_to_unit(sampled);
            c->material.color = sampled_unit;
        }
}

t_color        shade_hit(t_data *d, t_comps c, int remaining)
{
        t_color color;
        t_color surface;
        t_color reflected;
        bool shadowed;
        int     x;

        x = 0;
        bump_map(&c);
        color = testcolor(0, 0, 0);
        while(x < d->world.light_count && x < MAX_LIGHTS)
        {
                shadowed = is_shadowed(d->world, c.over_point, d->world.light[x]);
                surface = lighting(d->world, d->world.light[x], c, shadowed);
                color = addition_color(color, surface);
                x++;
        }
	reflected = reflected_color(d, c, remaining);
        color = addition_color(color, reflected);
        return (color);
}

t_color color_at(t_data *d, t_ray r, int remaining)
{
        t_color         col;
        t_intersections xs;
        t_intersection  i;
        t_comps         c;

        col = testcolor(0, 0, 0);
        xs = intersect_world(d->world, r);
        i = hit(xs);
        if(!i.valid)
                return (col);
        c = prepare_computations(i, r);
        col = shade_hit(d, c, remaining);
        return (col);
}

t_camera camera(double field_of_view)
{
    t_camera c;
    double half_view;
    double aspect;

    ft_memset(&c, 0, sizeof(t_camera));
    c.field_of_view = field_of_view * M_PI / 180.0;
    if (c.field_of_view < 0.1)
        printf("Warning: FOV is very small; the camera may appear ultra-zoomed.\n");
    c.transform_c = identity_matrix();
    half_view = tan(c.field_of_view / 2.0);
    aspect = HSIZE / VSIZE;
    if (aspect >= 1.0)
    {
        c.half_width = half_view;
        c.half_height = half_view / aspect;
    }
    else
    {
        c.half_width = half_view * aspect;
        c.half_height = half_view;
    }
    c.pixel_size = (c.half_width * 2.0) / HSIZE;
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
    direction = subtract_tuples(pixel, origin);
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
        while(y < VSIZE)
        {
                x = 0;
                while(x < HSIZE)
                {
                        r = ray_for_pixel(data->world.camera, (double)x, (double)y);
                        clr = color_at(data, r, 4);
                        write_pixel(data->mlxb, x, y, convert_color(clr));
                        x++;
                }
                y++;
        }
}
