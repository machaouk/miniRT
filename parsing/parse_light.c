#include "../header.h"

bool    l_components(char **arr, t_tuple *p, t_color *color, double *ratio)
{
        char    **pt;
        char    **col;
        char    **rat;
        int     lenght;

        lenght = 0;
        pt = ft_split(arr[0], ',', &lenght);
        ft_malloc(0, 1, pt, free_arr);
        if(!pt || lenght != 3 || !switch_tuples(pt, p, NULL, 'p'))
                return (print_error("Invalid coordinate for 'L'\n"), false);

        rat = ft_split(arr[1], ',', &lenght);
        ft_malloc(0, 1, rat, free_arr);
        if(!rat || lenght != 1 || !switch_l_tuples(rat, NULL, ratio, 'r'))
                 return (print_error("ratio must be in [0,1] for 'L'\n"), false);

        col = ft_split(arr[2], ',', &lenght);
        ft_malloc(0, 1, col, free_arr);
        if(!col || lenght != 3 || !switch_l_tuples(col, color, NULL, 'c'))
                return (print_error("colors must be in [0,255] for 'L'\n"), false);

        *p = point((*p).x, (*p).y, (*p).z);
        // print_tuple("L point",*p);
        // print_color("L color", *color);
        // printf("L ratio %f\n", *ratio);
        return (true);
}

bool    fill_light(t_data *d, char *line)
{
        t_tuple p;
        t_color color;
        double  ratio;
        char    **arr;
        int     lenght;
        int     i;

        i = 0;
        if(d->world.light_count >= MAX_LIGHTS)
                return (print_error("Too many lights\n"), false);
        while(ft_isspace(line[i]))
                i++;
        arr = ft_split(line + 1, ' ', &lenght);
        ft_malloc(0, 1, arr, free_arr);
        if(!arr || lenght != 3)
                return (print_error("Invalid params for element: 'L'\n"), false);
        if(!l_components(arr, &p, &color, &ratio))
                return (false);
        color = multiply_color(color, ratio);
        d->world.light[d->world.light_count] = point_light(p, color);
        d->world.light_count++;
        return (true);
}

bool    a_components(char **arr, t_color *color, double *ratio)
{
        char    **col;
        char    **rat;
        int     lenght;

        lenght = 0;
        rat = ft_split(arr[0], ',', &lenght);
        ft_malloc(0, 1, rat, free_arr);
        if(!rat || lenght != 1 || !switch_l_tuples(rat, color, ratio, 'r'))
                 return (print_error("ratio must be in [0,1] for 'A'\n"), false);

        col = ft_split(arr[1], ',', &lenght);
        ft_malloc(0, 1, col, free_arr);
        if(!col || lenght != 3 || !switch_l_tuples(col, color, ratio, 'c'))
                return (print_error("colors must be in [0,255] for 'A'\n"), false);

        // print_color("A color", *color);
        // printf("A ratio %f\n", *ratio);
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
                        return (print_error("Invalid params for element: 'A'\n"), false);
                if(!a_components(arr, &color, &ratio))
                        return (false);
                d->world.ambient = multiply_color(color, ratio);
                d->world.ambient_count++;
        }
        else
                return (print_error("Only one ambient light allowed\n"), false);
        return (true);
}
