#include "../header.h"


#include "../header.h"

void creat_cone(t_cone *cone)
{
    if (!cone)
        return;

    // Mark as valid
    cone->valid = true;

    // Default transform (identity means no translation/rotation/scale)
    cone->transform_c = identity_matrix();

    // Infinite double-napped cone along +y/-y
    cone->minimum = -1;
    cone->maximum = 1;

    // By default, the cone is open
    cone->closed = false;

    // Optional: radius at any y is |y| (for intersections and caps)
    // Initialize material
    cone->material = material();

    // If you want, you can also initialize center and direction
    cone->center = point(0, 0, 0);       // tip at origin
    cone->direction = vector(0, 1, 0);   // default axis along +y
}


bool    co_components(t_data *d, char **arr, t_cone *co)
{
        int     lenght;

        ft_memset(co, 0, sizeof(t_cone));
        if(!parse_point(arr[0], &co->center))
                return (print_error("Invalid coordinate for 'co'\n"), false);
        if(!parse_vector(arr[1], &co->direction))
                return (print_error("Invalid vector of axis for 'co'\n"), false);        
        if(!parse_double(arr[2], &co->radius) || co->radius < 0.1 || co->radius > 1000.0)
                 return (print_error("Invalid diameter for 'co'\n"), false);
        co->radius = co->radius / 2;
        if(!parse_double(arr[3], &co->height) || co->height < 0.1 || co->height > 1000.0)
                 return (print_error("Invalid hiegth for 'co'\n"), false);
        co->material = material();
        if(!parse_color(arr[4], &co->material.color))
                return (print_error("colors must be in [0,255] for 'co'\n"), false);
        lenght = 5;
        while(arr[lenght])
        {
                if(!parse_extra_args(d, arr[lenght], co, CONE))
                        return (false);
                lenght++;
        }
        creat_cone(co);
        return (true);
}

bool    fill_cone(t_data *d, char *line)
{
        t_cone      co;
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
                return (print_error("Invalid params for element: 'co'\n"), false);
        if(!co_components(d, arr, &co))
                return (false);
        add_world(d, &co, CONE);
        return (true);
}

