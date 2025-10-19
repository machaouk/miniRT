#include "../header.h"


bool    a_components(char **arr, t_color *color, double *ratio)
{
        char    **col;
        char    **rat;
        int     lenght;

        lenght = 0;
        rat = ft_split(arr[0], ',', &lenght);
        ft_malloc(0, 1, rat, free);
        if(!rat || lenght != 1 || !switch_l_tuples(rat, color, ratio, 'r'))
                 return (print_error("ratio must be in [0,1] for 'A'\n"), false);

        col = ft_split(arr[1], ',', &lenght);
        ft_malloc(0, 1, col, free_arr);
        if(!col || lenght != 3 || !switch_l_tuples(col, color, ratio, 'c'))
                return (print_error("colors must be in [0,255] for 'A'\n"), false);

        print_color("A color", *color);
        printf("A ratio %f\n", *ratio);
        return (true);
}

bool    fill_ambient(t_data *d, char *line)
{
        t_color color;
        double  ratio;
        char    **arr;
        int     lenght;
        int     i;

        if(!d->world.ambient_count)
        {
                i = 0;
                while(ft_isspace(line[i]))
                        i++;
                arr = ft_split(line + 1, ' ', &lenght);
                ft_malloc(0, 1, arr, free_arr);
                if(!arr || lenght != 2)
                        return (ft_msg("Invalid params for element: '", line[i]));
                if(!a_components(arr, &color, &ratio))
                        return (false);
                d->world.ambient = multiply_color(color, ratio);
                d->world.ambient_count++;
        }
        else
                return (print_error("Only one ambient light needed\n"), false);
        return (true);
}
