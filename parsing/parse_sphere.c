#include "../header.h"


bool    sp_components(char **arr, t_tuple *c, t_color *col, double *d)
{
        char    **cntr;
        char    **colr;
        char    **dmtr;
        int     lenght;

        lenght = 0;
        cntr = ft_split(arr[0], ',', &lenght);
        ft_malloc(0, 1, cntr, free_arr);
        if(!cntr || lenght != 3 || !switch_tuples(cntr, c, d, 'r'))
                return (print_error("Invalid coordinate for 'sp'\n"), false);

        dmtr = ft_split(arr[1], ',', &lenght);
        ft_malloc(0, 1, dmtr, free_arr);
        if(!dmtr || lenght != 1 || !switch_l_tuples(dmtr, col, d, 'd'))
                 return (print_error("Invalid diameter for 'C'\n"), false);

        colr = ft_split(arr[2], ',', &lenght);
        ft_malloc(0, 1, colr, free_arr);
        if(!colr || lenght != 3 || !switch_l_tuples(colr, col, d, 'c'))
                return (print_error("colors must be in [0,255] for 'sp'\n"), false);

        *c = point((*c).x, (*c).y, (*c).z);

        print_tuple("sp point",*c);
        print_color("sp color", *col);
        printf("sp ratio %f\n", *d);
        return (true);
}

bool    fill_sphere(t_data *d, char *line)
{
        t_tuple center;
        t_color color;
        double  diameter;
        char    **arr;
        int     lenght;
        int     i;

        i = 0;
        if(d->world.count >= MAX_OBJECTS)
                return (print_error("Too many objects\n"), false);
        while(ft_isspace(line[i]))
                i++;
        arr = ft_split(line + 1, ' ', &lenght);
        ft_malloc(0, 1, arr, free_arr);
        if(!arr || lenght != 3)
                return (print_error("Invalid params for element: 'sp'\n"), false);
        if(!sp_components(arr, &center, &color, &diameter))
                return (false);
        creat_sphere(d, center, color, diameter);
        return (true);
}

void  creat_sphere(t_data *d, t_tuple center, t_color color, double diameter)
{
        t_sphere  sp;

        sp.id = d->world.count;
        sp.material = material();
        sp.material.color = color;
        sp.radius = diameter / 2;
        sp.transform_s = multiplying_matrix(translation(center.x, center.y, center.z), scaling(sp.radius, sp.radius, sp.radius));
        sp.valid = true;
        d->world.obj[d->world.count].type = SPHERE;
        d->world.obj[d->world.count].shape.sp = sp;
        d->world.obj[d->world.count].valid = true;
        d->world.count++;
}
