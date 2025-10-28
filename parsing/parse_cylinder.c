#include "../header.h"


void    create_cylinder(t_cylinder *cy)
{
        cy->transform_c = identity_matrix();
        cy->radius = 1;
        cy->material = material();
        cy->center = point(0,0,0);
        cy->minimum = -1;
        cy->maximum = 1;
        cy->closed =0;
        cy->valid = true;
}

bool    cy_components(t_data *d, char **arr, t_cylinder *cy)
{
        int     lenght;
        ft_memset(cy, 0, sizeof(t_cylinder));
        if(!parse_point(arr[0], &cy->center))
                return (print_error("Invalid coordinate for 'cy'\n"), false);

        if(!parse_vector(arr[1], &cy->direction))
                return (print_error("Invalid vector of axis for 'cy'\n"), false);        
        if(!parse_double(arr[2], &cy->radius) || cy->radius < 0.1 || cy->radius > 1000.0)
                 return (print_error("Invalid diameter for 'cy'\n"), false);

        if(!parse_double(arr[3], &cy->height) || cy->height < 0.1 || cy->height > 1000.0)
                 return (print_error("Invalid hiegth for 'cy'\n"), false);
        cy->material = material();
        if(!parse_color(arr[4], &cy->material.color))
                return (print_error("colors must be in [0,255] for 'cy'\n"), false);
        lenght = 5;
        while(arr[lenght])
        {
                if(!parse_extra_args(d, arr[lenght], cy, CYLINDER))
                        return (false);
                lenght++;
        }
        create_cylinder(cy);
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
        arr = ft_split(line + i, ' ', &lenght);
        ft_malloc(0, 1, arr, free_arr);
        if(!arr || lenght < 5)
                return (print_error("Invalid params for element: 'cy'\n"), false);
        if(!cy_components(d, arr, &cy))
                return (false);
        add_world(d, &cy, CYLINDER);
        return (true);
}

