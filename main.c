#include "header.h"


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
        // whole_scene();
        // printf("Done!\n");
        t_data  data;

        ft_memset(&data, 0, sizeof(t_data));
        data.mlxb.mlx = mlx_init();
        if(!data.mlxb.mlx)
                ft_destroy(&data, "Error: mlx_init failed\n");
        parse_data(&data, argc, argv);
        mlx_setup(&data);
        print_scene(data);

        // data.world.bump_mapping = true;
        // if(!load_images(&data, &data.img, "texture/moon_diffuse.xpm"))
        //         ft_destroy(&data, "imag\n");
        // if(!load_images(&data, &data.bump_img, "texture/moon_normal.xpm"))
        //         ft_destroy(&data, "bump imag\n");
        // if (!data.img.addr || !data.bump_img.addr)
        //         ft_destroy(&data, "Error: texture not loaded\n");
        // printf("after load images\n");

        
        render(&data);
        mlx_put_image_to_window(data.mlxb.mlx, data.mlxb.win, data.mlxb.img, 0, 0);
        printf("Window ready. Press ESC or close window to exit.\n");
        mlx_hook(data.mlxb.win, 2, 1L << 0, ft_close, &data);
        mlx_hook(data.mlxb.win, 17, 0, handle_window_close, &data);
        mlx_loop(data.mlxb.mlx);
        ft_destroy(&data, NULL);
        return (0);
}

