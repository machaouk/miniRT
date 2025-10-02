// #include "../header.h"

// void    ft_init_mlx(t_data *data)
// {
//         data->mlxb.mlx = mlx_init();
//         data->mlxb.win = mlx_new_window(data->mlxb.mlx, 500, 500, "Clock");
//         data->mlxb.img = mlx_new_image(data->mlxb.mlx, 500, 500);
//         data->mlxb.addr = mlx_get_data_addr(data->mlxb.img, &data->mlxb.bpp, &data->mlxb.line_len, &data->mlxb.endian);
// }

// void render_scene(t_data *data)
// {
//         t_sphere floor = creat_sphere(3);
//         floor.transform_s = scaling(10, 0.01, 10);
//         floor.material = material();
//         floor.material.color = testcolor(1, 0.9, 0.9);
//         floor.material.specular = 0;

//         t_sphere left_wall = creat_sphere(4);
//         left_wall.transform_s = multiplying_matrix(translation(0, 0, 5), multiplying_matrix(rotation_y((-M_PI) / 4),
//         multiplying_matrix(rotation_x(M_PI/2), scaling(10, 0.01, 10))));
//         left_wall.material = floor.material;

//         t_sphere right_wall = creat_sphere(5);
//         right_wall.transform_s = multiplying_matrix(translation(0, 0, 5), multiplying_matrix(rotation_y(M_PI/4), 
//         multiplying_matrix(rotation_x(M_PI/2), scaling(10, 0.01, 10))));
//         right_wall.material = floor.material;

//         t_sphere s = creat_sphere(0);
//         s.transform_s = multiplying_matrix(scaling(0.7, 0.7, 0.7), translation(-2, 1, 0));
//         s.material = material();
//         s.material.color = testcolor(0.7, 0.5, 0.9);

//         t_sphere s2 = creat_sphere(1);
//         s2.transform_s = multiplying_matrix(scaling(0.7, 0.7, 0.7),translation(2, 1, 0));
//         s2.material = material();
//         s2.material.color = testcolor(0.3, 0.9, 0.9);

//         t_sphere s3 = creat_sphere(2);
//         s3.transform_s = multiplying_matrix(scaling(0.7, 0.7, 0.7), translation(0, 1.5, 0));
//         s3.material = material();
//         s3.material.color = testcolor(1, 0.5, 0.6);

//         data->world.count = 6;
//         data->world.valid = true;
//         data->world.obj[0] = creat_obj(SPHERE, floor);
//         data->world.obj[1] = creat_obj(SPHERE, left_wall);
//         data->world.obj[2] = creat_obj(SPHERE, right_wall);
//         data->world.obj[3] = creat_obj(SPHERE, s);
//         data->world.obj[4] = creat_obj(SPHERE, s2);
//         data->world.obj[5] = creat_obj(SPHERE, s3);
//         data->world.light = point_light(point(-10, 10, -10), testcolor(1, 1, 1));

//         data->camere = camera(400, 200, M_PI/3);
//         // data->camere.transform_c = view_transform(point(0, 0, -5), point(0, 0, 0), vector(0, 1, 0));
//         data->camere.transform_c = view_transform(point(0, 1.5, -5),  point(0, 1, 0), vector(0, 1, 0));
        
//         ft_init_mlx(data);
//         render(data);
        
//         mlx_put_image_to_window(data->mlxb.mlx, data->mlxb.win, data->mlxb.img, 0, 0);
//         printf("finish\n");
// }


// void     circle(void)
// {
//         t_data  data;

//         put_null(&data);
//         render_scene(&data);

//         mlx_hook(data.mlxb.win, 2, 1L << 0, ft_close, &data);
//         mlx_hook(data.mlxb.win, 17, 0, handle_window_close, &data);
//         mlx_loop(data.mlxb.mlx);
// }




































// #include "../header.h"

// void    ft_init_mlx(t_data *data)
// {
//         data->mlxb.mlx = mlx_init();
//         data->mlxb.win = mlx_new_window(data->mlxb.mlx, 500, 500, "Clock");
//         data->mlxb.img = mlx_new_image(data->mlxb.mlx, 500, 500);
//         data->mlxb.addr = mlx_get_data_addr(data->mlxb.img, &data->mlxb.bpp, &data->mlxb.line_len, &data->mlxb.endian);
// }
// void    init_win(t_window *win)
// {
//         win->wall_z = 10;
//         win->wall_size = 7.0;
//         win->world_x = 0.0;
//         win->world_y = 0.0;
// }

// void    my_mlx_pixel_put(char *addr, int x, int y, int color, int line_len, int bpp)
// {
//     char    *dst;

//     dst = addr + (y * line_len + x * (bpp / 8));
//     *(unsigned int*)dst = color;
// }

// void render_scene(t_data *data)
// {
//     int  y;
//     int  x;
//     int  canvas_pixels;
//     double  pixel_size;
//     double  half;
//     t_ray     r;
//     t_ray rr;
//     t_intersections   xs;
//     t_ray local_ray;
//     t_tuple pixel_position;
//     t_matrix inv;
// ////////
//     // create sphere
//     t_sphere s = creat_sphere(1);
//     s.transform_s = identity_matrix();
//     s.material = material();
//     s.material.color = testcolor(1, 0.2, 0.5);
// /////////
//     ft_init_mlx(data);
//     init_win(&data->window);

//     canvas_pixels = 300;
//     pixel_size = data->window.wall_size / (double)canvas_pixels;
//     half = data->window.wall_size / 2;

//     // camera ray origin
//     r = creat_ray(point(0, 0, -5), vector(0, 0, 0));
//     // s.transform_s = multiplying_matrix(shearing(0, 0.5, 0, 0, 0, 0), scaling(0.5, 1, 1));
//     y = 0;
//     while (y < (canvas_pixels - 1))
//     {
//         data->window.world_y = half - (pixel_size * (double)y);
//         x = 0;
//         while (x < (canvas_pixels - 1))
//         {
//             data->window.world_x = -half + (pixel_size * (double)x);

//             // ray through pixel
//             pixel_position = point(data->window.world_x, data->window.world_y, data->window.wall_z);
//             rr = creat_ray(r.origin, normalize(subtract_tuples(pixel_position, r.origin)));

//             inv = inverse(s.transform_s);
//             if (!inv.valid)
//                 ft_destroy(data);

//             local_ray = transform(rr, inv);
//             xs = intersect(s, local_ray);
//             if (!xs.valid)
//                 ft_destroy(data);

//             t_intersection h = hit(xs);
//             //modification by zineb
//             if (h.valid)
//             {
//                 // hit point & shading
//                 t_tuple hit_point = position(local_ray, h.t);
//                 t_tuple normal = normal_at_sphere_with_transform(h.object.shape.sp.transform_s, hit_point);
//                 t_tuple eye = negate(local_ray.direction);

//                 t_light light = point_light(point(-10, 10, -10), testcolor(1, 1, 1));
//                 t_color col = lighting(h.object.shape.sp.material, light, hit_point, eye, normal);

//                 // convert to RGB
//                 int r = (int)(fmin(fmax(col.red, 0.0), 1.0) * 255);
//                 int g = (int)(fmin(fmax(col.green, 0.0), 1.0) * 255);
//                 int b = (int)(fmin(fmax(col.blue, 0.0), 1.0) * 255);
//                 int pixel_color = (r << 16) | (g << 8) | b;

//                 my_mlx_pixel_put(data->mlxb.addr, x, y, pixel_color, data->mlxb.line_len, data->mlxb.bpp);
//             }

//             x++;
//         }
//         y++;
//     }

//     mlx_put_image_to_window(data->mlxb.mlx, data->mlxb.win, data->mlxb.img, 0, 0);
// }


// void     circle(void)
// {
//         t_data  data;

//         put_null(&data);
//         render_scene(&data);

//         mlx_hook(data.mlxb.win, 2, 1L << 0, ft_close, &data);
//         mlx_hook(data.mlxb.win, 17, 0, handle_window_close, &data);
//         mlx_loop(data.mlxb.mlx);
// }