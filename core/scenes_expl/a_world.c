#include "../header.h"

void    ft_init_mlx(t_data *data, t_canvas canvas)
{
        (void)canvas;
        printf("hsize %ld vsize%ld\n", data->camere.hsize, data->camere.vsize);
        data->mlxb.mlx = mlx_init();
        data->mlxb.win = mlx_new_window(data->mlxb.mlx, 600, 600, "My Window");
        data->mlxb.img = mlx_new_image(data->mlxb.mlx, 600, 600);
        data->mlxb.addr = mlx_get_data_addr(data->mlxb.img, &data->mlxb.bpp, &data->mlxb.line_len, &data->mlxb.endian);
}
void    init_win(t_window *win)
{
        win->wall_z = 10;
        win->wall_size = 7.0;
        win->world_x = 0.0;
        win->world_y = 0.0;
}

void    my_mlx_pixel_put(char *addr, int x, int y, int color, int line_len, int bpp)
{
    char    *dst;

    dst = addr + (y * line_len + x * (bpp / 8));
    *(unsigned int*)dst = color;
}

void    render_scene(t_data *data)
{
        printf("here\n");
        t_sphere        floor;
        t_sphere        left_wall;
        t_sphere        right_wall;
        t_sphere        middle;
        t_sphere        right;
        t_sphere        left;
        t_world         w;
        t_camera        c;
        t_canvas        canvas;

        floor = creat_sphere(1);
        floor.transform_s = scaling(10, 0.01, 10);
        floor.material = material();
        floor.material.color = testcolor(1, 0.9, 0.9);
        floor.material.specular = 0;

        left_wall = creat_sphere(2);
        left_wall.transform_s = multiplying_matrix(multiplying_matrix(translation(0, 0, 5), rotation_y((-M_PI) / 4)),
        multiplying_matrix(rotation_x(M_PI/2), scaling(10, 0.01, 10)));
        left_wall.material = floor.material;

        right_wall = creat_sphere(3);
        right_wall.transform_s = multiplying_matrix(multiplying_matrix(translation(0, 0, 5), rotation_y(M_PI/4)), multiplying_matrix(rotation_x(M_PI/2), scaling(10, 0.01, 10)));
        right_wall.material = floor.material;

        middle = creat_sphere(4);
        middle.transform_s = translation(-0.5, 1, 0.5);
        middle.material = material();
        middle.material.color = testcolor(0.1, 1, 0.5);
        middle.material.diffuse = 0.7;
        middle.material.specular = 0.3;

        right = creat_sphere(6);
        right.transform_s = multiplying_matrix(translation(1.5, 0.5, -0.5), scaling(0.5, 0.5, 0.5));
        right.material = material();
        right.material.color = testcolor(0.5, 1, 0.1);
        right.material.diffuse = 0.7;
        right.material.specular = 0.3;

        left = creat_sphere(7);
        left.transform_s = multiplying_matrix(translation(-1.5, 0.33, -0.75), scaling(0.33, 0.33, 0.33));
        left.material = material();
        left.material.color = testcolor(1, 0.8, 0.1);
        left.material.diffuse = 0.7;
        left.material.specular = 0.3;

        w.light = point_light(point(-10, 10, -10), testcolor(1, 1, 1));
        c = camera(400, 200, M_PI/3);
        c.transform_c = view_transform(point(0, 1.5, -5), point(0, 1, 0), vector(0, 1, 0));
        
        w.count = 6;
        w.valid = true;
        w.obj[0] = creat_obj(SPHERE, floor);
        w.obj[1] = creat_obj(SPHERE, left_wall);
        w.obj[2] = creat_obj(SPHERE, right_wall);
        w.obj[3] = creat_obj(SPHERE, middle);
        w.obj[4] = creat_obj(SPHERE, right);
        w.obj[5] = creat_obj(SPHERE, left);

        data->camere = c;
        data->world = w;
        
        ft_init_mlx(data, canvas);
        // init_win(&data->window);
        render(*data);
        
        mlx_put_image_to_window(data->mlxb.mlx, data->mlxb.win, data->mlxb.img, 0, 0);
        printf("finish\n");
}


void     whole_scene(void)
{
        t_data  data;

        put_null(&data);
        render_scene(&data);

        mlx_hook(data.mlxb.win, 2, 1L << 0, ft_close, &data);
        mlx_hook(data.mlxb.win, 17, 0, handle_window_close, &data);
        mlx_loop(data.mlxb.mlx);
}
