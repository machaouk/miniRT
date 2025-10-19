// #include "../header.h"

// // Initialize mlx and image buffer
// void ft_init_mlx(t_data *data, t_canvas canvas)
// {
//     (void)canvas;
//     data->mlxb.mlx = mlx_init();
//     data->mlxb.win = mlx_new_window(data->mlxb.mlx,
//         data->camere.hsize, data->camere.vsize, "Pattern Test");
//     data->mlxb.img = mlx_new_image(data->mlxb.mlx,
//         data->camere.hsize, data->camere.vsize);
//     data->mlxb.addr = mlx_get_data_addr(data->mlxb.img,
//         &data->mlxb.bpp, &data->mlxb.line_len, &data->mlxb.endian);
// }

// void render_scene(t_data *data)
// {
//     t_sphere floor, left_wall, right_wall, middle, right, left;
//     t_world w;
//     t_camera c;
//     t_canvas canvas;
//     t_pattern stripe;

//     // --- STRIPE PATTERN ---
//     stripe = stripe_pattern(testcolor(1, 1, 1), testcolor(0, 0, 0));
//     // Make stripes narrower
//     stripe.transform_pat = scaling(0.25, 0.25, 0.25);
//     stripe.valid = 1;

//     // --- FLOOR ---
//     floor = creat_sphere(1);
//     floor.transform_s = scaling(10, 0.01, 10);
//     floor.material = material();
//     floor.material.pattern = stripe;
//     floor.material.pattern.valid = 1;
//     floor.material.specular = 0;

//     // --- LEFT WALL ---
//     left_wall = creat_sphere(2);
//     left_wall.transform_s = multiplying_matrix(
//         translation(0, 0, 5),
//         multiplying_matrix(rotation_y(-M_PI / 4),
//         multiplying_matrix(rotation_x(M_PI / 2),
//         scaling(10, 0.01, 10))));
//     left_wall.material = material();
//     left_wall.material.pattern = stripe;
//     left_wall.material.pattern.valid = 1;
//     left_wall.material.specular = 0;

//     // --- RIGHT WALL ---
//     right_wall = creat_sphere(3);
//     right_wall.transform_s = multiplying_matrix(
//         translation(0, 0, 5),
//         multiplying_matrix(rotation_y(M_PI / 4),
//         multiplying_matrix(rotation_x(M_PI / 2),
//         scaling(10, 0.01, 10))));
//     right_wall.material = material();
//     right_wall.material.pattern = stripe;
//     right_wall.material.pattern.valid = 1;
//     right_wall.material.specular = 0;

//     // --- MIDDLE SPHERE ---
//     middle = creat_sphere(4);
//     middle.transform_s = translation(-0.5, 1, 0.5);
//     middle.material = material();
//     middle.material.diffuse = 0.7;
//     middle.material.specular = 0.3;
//     middle.material.pattern = stripe;
//     middle.material.pattern.valid = 1;
//     // Rotate and scale pattern for variety
//     middle.material.pattern.transform_pat =
//         multiplying_matrix(rotation_y(M_PI / 4), scaling(0.25, 0.25, 0.25));

//     // --- RIGHT SPHERE ---
//     right = creat_sphere(6);
//     right.transform_s = multiplying_matrix(
//         translation(1.5, 0.5, -0.5),
//         scaling(0.5, 0.5, 0.5));
//     right.material = material();
//     right.material.diffuse = 0.7;
//     right.material.specular = 0.3;
//     right.material.pattern = stripe;
//     right.material.pattern.valid = 1;

//     // --- LEFT SPHERE ---
//     left = creat_sphere(7);
//     left.transform_s = multiplying_matrix(
//         translation(-1.5, 0.33, -0.75),
//         scaling(0.33, 0.33, 0.33));
//     left.material = material();
//     left.material.diffuse = 0.7;
//     left.material.specular = 0.3;
//     left.material.pattern = stripe;
//     left.material.pattern.valid = 1;

//     // --- LIGHT & CAMERA ---
//     w.light = point_light(point(-10, 10, -10), testcolor(1, 1, 1));
//     c = camera(400, 200, M_PI / 3);
//     c.transform_c = view_transform(point(0, 1.5, -5),
//                                    point(0, 1, 0),
//                                    vector(0, 1, 0));

//     // --- ADD OBJECTS TO WORLD ---
//     w.count = 6;
//     w.valid = true;
//     w.obj[0] = creat_obj(SPHERE, floor);
//     w.obj[0].transform_obj = floor.transform_s; // important
//     w.obj[1] = creat_obj(SPHERE, left_wall);
//     w.obj[1].transform_obj = left_wall.transform_s; // important
//     w.obj[2] = creat_obj(SPHERE, right_wall);
//     w.obj[2].transform_obj = right_wall.transform_s; // important
//     w.obj[3] = creat_obj(SPHERE, middle);
//     w.obj[3].transform_obj = middle.transform_s; // important
//     w.obj[4] = creat_obj(SPHERE, right);
//     w.obj[4].transform_obj = right.transform_s; // important
//     w.obj[5] = creat_obj(SPHERE, left);
//     w.obj[5].transform_obj = left.transform_s; // important

//     // --- RENDER ---
//     data->camere = c;
//     data->world = w;
//     ft_init_mlx(data, canvas);
//     render(data);
//     mlx_put_image_to_window(data->mlxb.mlx,
//                             data->mlxb.win,
//                             data->mlxb.img, 0, 0);
//     printf("Render finished ✅\n");
// }


// void whole_scene(void)
// {
//     t_data data;
//     put_null(&data);
//     render_scene(&data);
//     mlx_hook(data.mlxb.win, 2, 1L << 0, ft_close, &data);
//     mlx_hook(data.mlxb.win, 17, 0, handle_window_close, &data);
//     mlx_loop(data.mlxb.mlx);
// }

// void     scene_plane(void)
// {
//         t_data  data;

//         put_null(&data);
//         render_scene(&data);

//         mlx_hook(data.mlxb.win, 2, 1L << 0, ft_close, &data);
//         mlx_hook(data.mlxb.win, 17, 0, handle_window_close, &data);
//         mlx_loop(data.mlxb.mlx);
// }