// #include "../header.h"

// void    clock(void)
// {
//         t_data  d;
//         d.mlxb.mlx = mlx_init();
//         d.mlxb.win = mlx_new_window(d.mlxb.mlx, 400, 300, "Clock");

//         int canvas_w = 400;
//         int canvas_h = 300;
//         double scale = 100.0;


//         t_tuple p = {0, 0, 1, 1};


//         for (int i = 0; i < 12; i++)
//         {
//                 t_tuple temp = p;
//                 t_matrix r = rotation_y(i * M_PI / 6);


//                 temp = multi_matrix_tuple(r, temp);


//                 int screen_x = (int)(temp.x * scale + canvas_w / 2);
//                 int screen_y = (int)(temp.z * scale + canvas_h / 2);

//                 mlx_pixel_put(d.mlxb.mlx, d.mlxb.win, screen_x, screen_y, 0x00FF00);
//         }
//         mlx_hook(d.mlxb.win, 2, 1L << 0, ft_close, &d);
//         mlx_hook(d.mlxb.win, 17, 0, handle_window_close, &d);
//         mlx_loop(d.mlxb.mlx);
//         ft_destroy(&d);
// }