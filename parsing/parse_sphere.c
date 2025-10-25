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

        // print_tuple("sp point",*c);
        // print_color("sp color", *col);
        // printf("sp ratio %f\n", *d);
        return (true);
}

bool    post_sp_texture(t_data *d, char **arr, int lenght, int count)
{
        if(lenght > 3 && !parse_texture(d, &d->world.obj[count].shape.sp.bump_img,
                &d->world.obj[count].shape.sp.img ,arr[3]))
                return (false);
        if(lenght == 5 && !parse_texture(d, &d->world.obj[count].shape.sp.bump_img,
                &d->world.obj[count].shape.sp.img ,arr[4]))
                return (false);
        d->world.obj[count].shape.sp.texture = true;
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
        if(!arr || (lenght != 3 && lenght != 4 && lenght != 5))
                return (print_error("Invalid params for element: 'sp'\n"), false);
        if(!sp_components(arr, &center, &color, &diameter))
                return (false);
        create_sphere(d, center, color, diameter);
        if(lenght > 3 && !post_sp_texture(d, arr, lenght, d->world.count - 1))
                return (false);
        return (true);
}

void  create_sphere(t_data *d, t_tuple center, t_color color, double diameter)
{
        t_matrix        m;
        double          r;

        r = diameter / 2;
        m = multiplying_matrix(translation(center.x, center.y, center.z), scaling(r, r, r));
        d->world.obj[d->world.count].shape.sp.id = d->world.count;
        d->world.obj[d->world.count].shape.sp.material = material();
        d->world.obj[d->world.count].shape.sp.material.color = color;
        d->world.obj[d->world.count].shape.sp.radius = r;
        d->world.obj[d->world.count].shape.sp.transform_s = m;
        d->world.obj[d->world.count].shape.sp.center = center; 
        d->world.obj[d->world.count].shape.sp.valid = true;
        d->world.obj[d->world.count].type = SPHERE;
        d->world.obj[d->world.count].valid = true;
        d->world.count++;
}
