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
