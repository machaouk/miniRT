#include "header.h"


// void print_matrix(matrix *m)
// {
//     for (int i = 0; i < m->rows; i++)
//     {
//         for (int j = 0; j < m->cols; j++)
//             printf("%.5f ", m->array[i][j]);
//         printf("\n");
//     }
// }

// void print_tuple(const char *label, tuple t)
// {
//     printf("%s(%.1f, %.1f, %.1f, %.1f)\n", label, t.x, t.y, t.z, t.w);
// }

// void print_ray(ray *r)
// {
//     printf("Ray:\n");
//     print_tuple("  origin: ", r->origin);
//     print_tuple("  direction: ", r->direction);
// }

// int main() {
//     ray *r = creat_ray(point(1, 2, 3), vector(0, 1, 0));
//     matrix  *m = scaling(2, 3, 4);
//     ray *r2 = transform(*r, m);

//     print_tuple("r.origin", r2->origin);
//     print_tuple("r.direction", r2->direction);

//     free_matrix(m);
//     free(r);
//     free(r2);
//     return 0;
// }
























// typedef struct s_point3d
// {
//     double x;
//     double y;
//     double z;
// } t_point3d;



void    my_mlx_pixel_put(char *addr, int x, int y, int color, int line_len, int bpp)
{
    char    *dst;

    dst = addr + (y * line_len + x * (bpp / 8));
    *(unsigned int*)dst = color;
}


//analog clock
int     main(void)
{
        void    *mlx;
        void    *win;
        ray     *r;
        double  wall_z = 10;
        double  wall_size = 7.0;
        double  canvas_pixels = 500;
        double  pixel_size = wall_size / canvas_pixels;
        double  half = wall_size / 2;
        // color   col = f_color(1, 0, 0);
        double y;
        double x;
        double  world_y;
        double  world_x;
        tuple   position;
        ray *rr;
        intersections   *xs;
        sphere  *s = creat_sphere(1);
        void    *img;
        char    *addr;
        int     bpp;
        int     line_len;
        int     endian;


        mlx = mlx_init();
        win = mlx_new_window(mlx, 500, 500, "Clock");
        r = creat_ray(point(0, 0, -5), vector(0,0,0));
        img = mlx_new_image(mlx, 500, 500);
        addr = mlx_get_data_addr(img, &bpp, &line_len, &endian);
        y = 0.0;
        // s->transform_s = shearing(1, 1, 0, 0, 0, 1);
        rr = NULL;
        // for (int j = 0; j < 500; j++){
        //     for (int l = 0; l < 500; l++)
        //         mlx_pixel_put(mlx, win, j, l, 0x0000FF00);
        // }
        while(y < (canvas_pixels - 1))
        {
            world_y = half - pixel_size * y;
            x = 0.0;
            while(x < (canvas_pixels - 1))
            {
                if(rr)
                    free(rr);
                world_x = -half + pixel_size * x;
                position = point(world_x, world_y, wall_z);
                //shoot rays through every pixel
                rr = creat_ray(r->origin, normalize(subtract_tuples(position, r->origin)));
                xs = intersect(s, *rr);
                if (hit(xs))
                    my_mlx_pixel_put(addr, x, y, 0xFFC0CB, line_len, bpp);
                x++;
            } 
            y++;
        }

        mlx_put_image_to_window(mlx, win, img, 0, 0);
        mlx_loop(mlx);
        free(rr);
        free(r);
        free(xs);
        mlx_destroy_window(mlx, win);
        mlx_destroy_display(mlx);
        free(mlx);
        return 0;
}