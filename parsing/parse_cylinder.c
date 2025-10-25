#include "../header.h"


bool    cy_components_utl(char **arr, double *dt, double *hg, t_color *col)
{
        char    **colr;
        char    **dmtr;
        char    **hght;
        int     lenght;

        dmtr = ft_split(arr[2], ',', &lenght);
        ft_malloc(0, 1, dmtr, free_arr);
        if(!dmtr || lenght != 1 || !switch_l_tuples(dmtr, NULL, dt, 'd'))
                 return (print_error("Invalid diameter for 'cy'\n"), false);
        hght = ft_split(arr[3], ',', &lenght);
        ft_malloc(0, 1, hght, free_arr);
        if(!hght || lenght != 1 || !switch_l_tuples(hght, NULL, hg, 'd'))
                 return (print_error("Invalid hiegth for 'cy'\n"), false);
        colr = ft_split(arr[4], ',', &lenght);
        ft_malloc(0, 1, colr, free_arr);
        if(!colr || lenght != 3 || !switch_l_tuples(colr, col, NULL, 'c'))
                return (print_error("colors must be in [0,255] for 'cy'\n"), false);
        return (true);
}

bool    cy_components(char **arr, t_cylinder *cy)
{
        t_tuple center;
        t_tuple vect;
        t_color color;
        double  diameter;
        double  hieght;
        char    **cntr;
        char    **vec;
        int     lenght;

        lenght = 0;
        cntr = ft_split(arr[0], ',', &lenght);
        ft_malloc(0, 1, cntr, free_arr);
        if(!cntr || lenght != 3 || !switch_tuples(cntr, &center, NULL, 'r'))
                return (print_error("Invalid coordinate for 'cy'\n"), false);
        vec = ft_split(arr[1], ',', &lenght);
        ft_malloc(0, 1, vec, free_arr);
        if(!vec || lenght != 3 || !switch_tuples(vec, &vect, NULL, 'd'))
                return (print_error("Invalid vector of axis for 'cy'\n"), false);        
        if(!cy_components_utl(arr, &diameter, &hieght, &color))
                return (false);
        center = point(center.x, center.y, center.z);
        vect = vector(vect.x, vect.y, vect.z);
        
        // print_tuple("cy center",center);
        // print_tuple("cy vector",vect);
        // print_color("cy color", color);
        // printf("cy diameter %f\n", diameter);
        // printf("cy hieght %f\n", hieght);
        cy->material.color = color;
        *cy = create_cylinder(center, vect, diameter / 2, hieght);
        return (true);
}

bool    fill_cylinder(t_data *d, char *line)
{
        t_cylinder      cy;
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
        if(!arr || lenght != 5)
                return (print_error("Invalid params for element: 'cy'\n"), false);
        if(!cy_components(arr, &cy))
                return (false);
        d->world.obj[d->world.count].type = CYLINDER;
        d->world.obj[d->world.count].shape.cyl = cy;
        d->world.obj[d->world.count].valid = true;
        d->world.count++;
        return (true);
}

