// #include "../header.h"

// void    ft_init_mlx(t_data *data)
// {
//         data->mlxb.mlx = mlx_init();
//         data->mlxb.win = mlx_new_window(data->mlxb.mlx, data->camere.hsize, data->camere.vsize, "My Window");
//         data->mlxb.img = mlx_new_image(data->mlxb.mlx, data->camere.hsize, data->camere.vsize);
//         data->mlxb.addr = mlx_get_data_addr(data->mlxb.img, &data->mlxb.bpp, &data->mlxb.line_len, &data->mlxb.endian);
// }

// void    render_scene(t_data *data)
// {
//         printf("here\n");
//         t_plane        floor;
//         t_plane        back_wall;
//         t_plane        left_wall;
//         t_plane         right_wall;
//         t_sphere        middle;
//         t_sphere        right;
//         t_sphere        left;
//         t_world         w;
//         t_camera        c;

//         floor = create_plane(1);
//         floor.material = material();
//         floor.material.color = testcolor(1, 0.9, 0.9);
//         floor.material.specular = 0.0;
//         floor.material.reflective = 0.7;

//         back_wall = create_plane(2);
//         back_wall.transform_p = multiplying_matrix(translation(0, 0, 5), rotation_x(M_PI / 2));
//         back_wall.material = material();
//         back_wall.material.specular = 0.0;
//         back_wall.material.color = testcolor(1, 0.6, 0.6);

//         left_wall = create_plane(3);
//         left_wall.transform_p = multiplying_matrix(translation(2, 0, 5), rotation_z(M_PI / 2));
//         left_wall.material = back_wall.material;
//         left_wall.material.color = testcolor(1, 0.6, 0.6);

//         right_wall = create_plane(2);
//         right_wall.transform_p = multiplying_matrix(translation(-4, 0, 5), rotation_z(M_PI / 2));
//         right_wall.material = back_wall.material;
//         right_wall.material.color = testcolor(1, 0.6, 0.6);

//         middle = creat_sphere(4);
//         middle.transform_s = translation(-0.5, 1, 0.5);
//         middle.material = material();
//         middle.material.color = testcolor(1, 0.2, 0.5);
//         middle.material.diffuse = 0.7;
//         middle.material.specular = 0.3;

//         right = creat_sphere(6);
//         right.transform_s = multiplying_matrix(translation(1.5, 0.5, -0.5), scaling(0.5, 0.5, 0.5));
//         right.material = material();
//         right.material.color = testcolor(0.5, 1, 0.1);
//         right.material.diffuse = 0.7;
//         right.material.specular = 0.3;

//         left = creat_sphere(7);
//         left.transform_s = multiplying_matrix(translation(-1.5, 0.33, -0.75), scaling(0.33, 0.33, 0.33));
//         left.material = material();
//         left.material.color = testcolor(1, 0.8, 0.1);
//         left.material.diffuse = 0.7;
//         left.material.specular = 0.3;

//         w.light[0] = point_light(point(-3.9, 7, -10), testcolor(0.5, 0.5, 0.5));
//         w.light[1] = point_light(point(3.9, 7, -10), testcolor(0.5, 0.5, 0.5));
//         w.light[2] = point_light(point(0, 7, -10), testcolor(0.5, 0.5, 0.5));
//         w.light_count = 3;
//         c = camera(400, 200, M_PI/3);
//         c.transform_c = view_transform(point(0, 1.5, -5), point(0, 1, 0), vector(0, 1, 0));
        
//         w.count = 7;
//         w.valid = true;
//         w.obj[0] = creat_obj(SPHERE, middle);
//         w.obj[1] = creat_obj(SPHERE, right);
//         w.obj[2] = creat_obj(SPHERE, left);
//         w.obj[3] = plane_obj(floor);
//         w.obj[4] = plane_obj(back_wall);
//         w.obj[5] = plane_obj(left_wall);
//         w.obj[6] = plane_obj(right_wall);

//         data->camere = c;
//         data->world = w;
        
//         ft_init_mlx(data);
//         render(data);
        
//         mlx_put_image_to_window(data->mlxb.mlx, data->mlxb.win, data->mlxb.img, 0, 0);
//         printf("finish\n");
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
