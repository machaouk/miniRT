// // ...existing code...
// #include "../header.h"

// // ...existing code...
// static t_object creat_obj_cone(t_type type, t_cone cone)
// {
//     t_object obj;

//     obj.type = type;
//     obj.shape.cone = cone;
//     obj.shape.cone.transform = cone.transform_c
//     // obj.transform_obj = cone.transform_c; // Important!
//     obj.valid = cone.valid;

//     // Assign the material directly
//     obj.shape.cone.material = cone.material;

//     // printf("[DEBUG] Cone object created: valid=%d, transform set\n", obj.valid);
//     return obj;
// }

// void ft_init_mlx(t_data *data)
// {
//     data->mlxb.mlx = mlx_init();
//     data->mlxb.win = mlx_new_window(data->mlxb.mlx,
//                                     (int)data->camere.hsize,
//                                     (int)data->camere.vsize,
//                                     "Single Cone");
//     data->mlxb.img = mlx_new_image(data->mlxb.mlx,
//                                    (int)data->camere.hsize,
//                                    (int)data->camere.vsize);
//     data->mlxb.addr = mlx_get_data_addr(data->mlxb.img,
//                                         &data->mlxb.bpp,
//                                         &data->mlxb.line_len,
//                                         &data->mlxb.endian);

//     // printf("[DEBUG] MLX initialized: win=%p, img=%p\n", data->mlxb.win, data->mlxb.img);
// }

// void render(t_data *data)
// {
//     t_ray r;
//     t_color clr;
//     int x, y;
//     t_intersections xs;

//     y = 0;
//     while (y < (int)data->camere.vsize)
//     {
//         x = 0;
//         while (x < (int)data->camere.hsize)
//         {
//             r = ray_for_pixel(data->camere, (double)x, (double)y);

//             if (x % 50 == 0 && y % 50 == 0)
//             {
//                 // print_tuple("[DEBUG] Ray origin", r.origin);
//                 // print_tuple("[DEBUG] Ray direction", r.direction);
//             }

//             xs = cone_intersect(data->world.obj[0].shape.cone, r);
//             if (xs.count > 0)
//             {
//                 // printf("[DEBUG] Hit at pixel (%d,%d), t=%.2f\n", x, y, xs.items[0].t);
//             }

//             clr = color_at(data->world, r, 4);

//             if (x % 50 == 0 && y % 50 == 0)
//             {
//                 // printf("[DEBUG] Pixel (%d,%d) color = (%.2f, %.2f, %.2f)\n",
//                     //    x, y, clr.red, clr.green, clr.blue);
//             }

//             write_pixel(data->mlxb, x, y, convert_color(clr));
//             x++;
//         }
//         y++;
//     }
// }

// void render_scene(t_data *data)
// {
//     t_cone cone;
//     t_world w;
//     t_camera c;

//     // === Single Cone ===
//     cone = creat_cone(point(0, 0, 0), vector(0, 1, 0), /*some_angle_or_radius*/ 1.0, INFINITY);
//     cone.transform_c = scaling(1, 1.5, 1); // scale/shape as needed
//     cone.material = material();
//     cone.material.color = testcolor(0.2, 0.7, 1); // bluish color
//     cone.material.diffuse = 0.7;
//     cone.material.specular = 0.3;
//     cone.closed = true;      // if your cone supports caps
//     cone.minimum = -10;        // if your cone struct has min/max
//     cone.maximum = 4;
//     cone.valid = true;
    

//     // printf("[DEBUG] Cone created: center=(%.2f,%.2f,%.2f)\n",
//         //    cone.center.x, cone.center.y, cone.center.z);
//     // printf("[DEBUG] Cone material color: (%.2f,%.2f,%.2f)\n",
//         //    cone.material.color.red, cone.material.color.green, cone.material.color.blue);

//     // === World ===
//     w.light = point_light(point(0, 0, -5), testcolor(1, 1, 1));
//     w.count = 1;
//     w.valid = true;
//     w.obj[0] = creat_obj_cone(CONE, cone);

//     // === Camera ===
//     c = camera(400, 200, M_PI / 3);
//     c.transform_c = view_transform(point(0, 3, -5), point(0, 1, 0), vector(0, 1, 0));

//     data->camere = c;
//     data->world = w;

//     // printf("[DEBUG] Camera created. Resolution: %zu x %zu\n", c.hsize, c.vsize);

//     // === Render ===
//     ft_init_mlx(data);

//     render(data);

//     mlx_put_image_to_window(data->mlxb.mlx, data->mlxb.win, data->mlxb.img, 0, 0);
//     printf("Cone rendered!\n");
// }

// // Entry point for the scene
// void whole_scene(void)
// {
//     t_data data;

//     ft_bzero(&data, sizeof(t_data)); // zero initialize
//     render_scene(&data);

//     mlx_hook(data.mlxb.win, 2, 1L << 0, ft_close, &data);
//     mlx_hook(data.mlxb.win, 17, 0, handle_window_close, &data);
//     mlx_loop(data.mlxb.mlx);
// }
// // ...existing code...