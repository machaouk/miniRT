#include "../header.h"


bool    valid_l_value(double f, char hint)
{
        if(hint == 'd')
        {
                if(f < 0.1 || f > 10000.0)
                        return (false);
        }
        else if(hint == 'r')
        {
                if(f < 0.0 || f > 1.0)
                        return (false);
        }
        else if(hint == 'c')
        {
                if(f < 0 || f > 255)
                        return (false);
        }
        return (true);
}

bool    switch_l_tuples(char **str, t_color *t, double *ratio, char hint)
{
        bool    flag;

        flag = true;
        if(hint == 'r' || hint == 'd')
        {
                *ratio = ft_atof(str[0], &flag);
                if(!flag || !valid_l_value(*ratio, hint))
                        return (false);       
        }
        else
        {
                (*t).red = ft_atof(str[0], &flag);
                if(!flag || !valid_l_value((*t).red, hint))
                        return (false);
                (*t).red = (*t).red / 255.0;
                (*t).green = ft_atof(str[1], &flag);
                if(!flag || !valid_l_value((*t).green, hint))
                        return (false);
                (*t).green = (*t).green / 255.0;
                (*t).blue = ft_atof(str[2], &flag);
                if(!flag || !valid_l_value((*t).blue, hint))
                        return (false);
                (*t).blue = (*t).blue / 255.0;
        }
        return (true);    
}

bool    l_components(char **arr, t_tuple *p, t_color *color, double *ratio)
{
        char    **pt;
        char    **col;
        char    **rat;
        int     lenght;

        lenght = 0;
        pt = ft_split(arr[0], ',', &lenght);
        ft_malloc(0, 1, pt, free_arr);
        if(!pt || lenght != 3 || !switch_tuples(pt, p, ratio, 'p'))
                return (print_error("Invalid coordinate for 'L'\n"), false);

        rat = ft_split(arr[1], ',', &lenght);
        ft_malloc(0, 1, rat, free);
        if(!rat || lenght != 1 || !switch_l_tuples(rat, color, ratio, 'r'))
                 return (print_error("ratio must be in [0,1] for 'L'\n"), false);

        col = ft_split(arr[2], ',', &lenght);
        ft_malloc(0, 1, col, free_arr);
        if(!col || lenght != 3 || !switch_l_tuples(col, color, ratio, 'c'))
                return (print_error("colors must be in [0,255] for 'L'\n"), false);

        *p = point((*p).x, (*p).y, (*p).z);
        print_tuple("L point",*p);
        print_color("L color", *color);
        printf("L ratio %f\n", *ratio);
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
                return (ft_msg("Invalid params for element: '", line[i]));
        if(!l_components(arr, &p, &color, &ratio))
                return (false);
        color = multiply_color(color, ratio);
        d->world.light[d->world.light_count] = point_light(p, color);
        d->world.light_count++;
        return (true);
}
