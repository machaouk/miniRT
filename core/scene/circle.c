#include "../header.h"

void    ft_init_mlx(t_data *data)
{
        data->mlxb.mlx = mlx_init();
        data->mlxb.win = mlx_new_window(data->mlxb.mlx, 500, 500, "Clock");
        data->mlxb.img = mlx_new_image(data->mlxb.mlx, 500, 500);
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
        int  y;
        int  x;
        int  canvas_pixels;
        double  pixel_size;
        double  half;
        t_ray     r;
        t_tuple   position;
        t_ray rr;
        t_intersections   xs;
        t_sphere  s = creat_sphere(1);


        ft_init_mlx(data);
        init_win(&data->window);
        canvas_pixels = 300;
        pixel_size = data->window.wall_size / (double)canvas_pixels;
        half = data->window.wall_size / 2;
        r = creat_ray(point(0, 0, -5), vector(0,0,0));
        // s.transform_s = multiplying_matrix(shearing(1, 0, 0, 0, 0, 0), scaling(0.5, 1, 1));
        t_ray local_ray;
        t_matrix inv;
        y = 0;
        while(y < (canvas_pixels - 1))
        {
            data->window.world_y = half - (pixel_size * (double)y);
            x = 0;
            while(x < (canvas_pixels - 1))
            {
                data->window.world_x = -half + (pixel_size * (double)x);
                position = point(data->window.world_x, data->window.world_y, data->window.wall_z);
                //shoot rays through every pixel
                rr = creat_ray(r.origin, normalize(subtract_tuples(position, r.origin)));
                inv = inverse(s.transform_s);
                if (!inv.valid)
                {
                        printf("Matrix inversion failed!\n");
                        ft_destroy(data);
                }
                local_ray = transform(rr, inv);
                xs = intersect(s, local_ray);
                if(!xs.valid)
                {
                        printf("Matrix inversion failed!\n");
                        ft_destroy(data);
                }
                if (hit(xs).valid)
                    my_mlx_pixel_put(data->mlxb.addr, x, y, 0xFFC0CB, data->mlxb.line_len, data->mlxb.bpp);
                x++;
                if(xs.items)
                        ft_free((void **)&xs.items);
            } 
            y++;
        }
        mlx_put_image_to_window(data->mlxb.mlx, data->mlxb.win, data->mlxb.img, 0, 0);
        if(xs.items)
                ft_free((void **)&xs.items);
}

void     circle(void)
{
        t_data  data;

        put_null(&data);
        render_scene(&data);

        mlx_hook(data.mlxb.win, 2, 1L << 0, ft_close, &data);
        mlx_hook(data.mlxb.win, 17, 0, handle_window_close, &data);
        mlx_loop(data.mlxb.mlx);
}
