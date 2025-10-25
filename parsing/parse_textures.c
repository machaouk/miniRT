#include "../header.h"

bool    parse_texture(t_data *d, t_texture *bump, t_texture *img, char *str)
{
        char    **arr;
        int     lenght;

        lenght = 0;
        arr = ft_split(str, ':', &lenght);
        ft_malloc(0, 1, arr, free_arr);  
        if(lenght != 2)
                return (print_error("Texture format: bump|texture:filename\n"), false);
        if(ft_strcmp("bump", arr[0]) == 0)
        {
                if(!load_images(d, bump, arr[1]))
                        return (false);
        }
        else if(ft_strcmp("texture", arr[0]) == 0)
        {
                if(!load_images(d, img, arr[1]))
                        return (false);
        }
        else
             return (print_error("Texture format: bump|texture:filename\n"), false);
        return (true); 
}

bool       load_images(t_data *d, t_texture *img, char *file_name)
{
        int     len;

        printf("file name %s\n", file_name);
        len = ft_strlen(file_name);
	if (ft_strcmp(file_name + (len - 4), ".xpm") != 0)
			ft_destroy(d, "Texture wrong extension\n");
        if(img->img != NULL)
                return (print_error("Only one texture neded"), false);
        img->img = mlx_xpm_file_to_image(d->mlxb.mlx, file_name, &img->width, &img->height);
        if(!img->img)
                return (print_error(file_name), false);
        img->addr = mlx_get_data_addr(img->img, &img->bpp, &img->line_len, &img->endian);
        if(!img->addr)
                return (print_error(file_name), false);
        return (true);
}

