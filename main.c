#include "header.h"


void print_matrix(t_matrix m)
{
    for (int i = 0; i < m.rows; i++)
    {
        for (int j = 0; j < m.colums; j++)
            printf("%.2f ", m.array[i][j]);
        printf("\n");
    }
}

void print_tuple(const char *label, t_tuple t)
{
    printf("%s(%f, %f, %f, %f)\n", label, t.x, t.y, t.z, t.w);
}
void print_color(const char *label, t_color t)
{
    printf("%s(%f, %f, %f)\n", label, t.red, t.green, t.blue);
}

void print_ray(t_ray r)
{
    printf("Ray:\n");
    print_tuple("  origin: ", r.origin);
    print_tuple("  direction: ", r.direction);
}

// void    print_matrix(t_matrix m)
// {
//     int i;
//     int j;

//     i = 0;
//     while(i < 4)
//     {
//         j = 0;
//         while(j < 4)
//         {
//             printf("%.0f, ", m.array[i][j]);
//             j++;
//         }
//         printf("\n");
//         i++;
//     }
// }


// int main(void)
// {
//     // circle();
//     // whole_scene();
//     scene_plane();
//     // reflection_scene();
//     return 0;
// }


// int main(void)
// {
//     // circle();
//     // whole_scene();
//     // scene_plane();
//     reflection_scene();
//     return 0;
// }

void    mlx_setup(t_data *data)
{
        data->mlxb.mlx = mlx_init();
        if(!data->mlxb.mlx)
                ft_destroy(data, "Error: mlx_init failed\n");
        data->mlxb.win = mlx_new_window(data->mlxb.mlx, HSIZE, VSIZE, "miniRT");
        if(!data->mlxb.win)
                ft_destroy(data, "Error: mlx_new_window failed\n");
        data->mlxb.img = mlx_new_image(data->mlxb.mlx, HSIZE, VSIZE);
        if(!data->mlxb.img)
                ft_destroy(data, "Error: mlx_new_image failed\n");
        data->mlxb.addr = mlx_get_data_addr(data->mlxb.img, &data->mlxb.bpp, &data->mlxb.line_len, &data->mlxb.endian);
        if(!data->mlxb.addr)
                ft_destroy(data, "Error: mlx_get_data_addr failed\n");
}

int     main(int argc, char **argv)
{
        t_data  data;

        ft_memset(&data, 0, sizeof(t_data));
        parse_data(&data, argc, argv);
        mlx_setup(&data);
        printf("to render---------------\n");
        render(&data);
        mlx_put_image_to_window(data.mlxb.mlx, data.mlxb.win, data.mlxb.img, 0, 0);
        printf("executes nicely\n");
        mlx_hook(data.mlxb.win, 2, 1L << 0, ft_close, &data);
        mlx_hook(data.mlxb.win, 17, 0, handle_window_close, &data);
        mlx_loop(data.mlxb.mlx);
        ft_destroy(&data, NULL);
        return (0);
}

