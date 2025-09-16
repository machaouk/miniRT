#include "header.h"

int     main(void)
{
        void *mlx = mlx_init();
        void *win = mlx_new_window(mlx, 400, 300, "Clock");

        int canvas_w = 400;
        int canvas_h = 300;
        double scale = 100.0;


        tuple p = {0, 0, 1, 1};


        for (int i = 0; i < 12; i++)
        {
                tuple temp = p;
                matrix *r = rotation_y(i * M_PI / 6);


                temp = multiply_matrix_tuple(*r, temp);


                int screen_x = (int)(temp.x * scale + canvas_w / 2);
                int screen_y = (int)(temp.z * scale + canvas_h / 2);

                mlx_pixel_put(mlx, win, screen_x, screen_y, 0x00FF00);
                
                free_matrix(r); 
        }

        mlx_loop(mlx);

        mlx_destroy_window(mlx, win);
        mlx_destroy_display(mlx);
        free(mlx);
        return 0;
}