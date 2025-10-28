#include "../header.h"

t_matrix transf_ma(double theta, t_matrix u_cross, t_matrix u_cross_squared)
{
    t_matrix trans_ma;
    int i;
    int j;
    double k;

    trans_ma = identity_matrix();
    i = 0;
    while (i < 3)
    {
        j = 0;
        while (j < 3)
        {
            k = 0.0;
            if (i == j)
                k = 1.0;
            trans_ma.array[i][j] = k
                + sin(theta) * u_cross.array[i][j]
                + (1.0 - cos(theta)) * u_cross_squared.array[i][j];
            j++;
        }
        i++;
    }
    return (trans_ma);
}

t_matrix rodrigues_formula(t_tuple final_dir, t_tuple ini_vector)
{
    t_tuple u;
    double theta;
    double dot;
    t_matrix u_cross;
    t_matrix u_cross_squared;
    t_matrix result;

//     ini_vector = normalize(ini_vector);
    final_dir = normalize(final_dir);
    u = cross(ini_vector, final_dir);
    if (scalars_equal(magnitude(u), 0.0))
        return (identity_matrix());
    u = normalize(u);
    dot = dot_product(ini_vector, final_dir);
//     if (dot > 1.0)
//         dot = 1.0;
//     if (dot < -1.0)
//         dot = -1.0;
    theta = acos(dot);
    u_cross = create_matrix(4, 4);
    u_cross.rows = 3;
    u_cross.colums = 3;
    u_cross.array[0][0] = 0.0;
    u_cross.array[0][1] = -u.z;
    u_cross.array[0][2] = u.y;
    u_cross.array[1][0] = u.z;
    u_cross.array[1][1] = 0.0;
    u_cross.array[1][2] = -u.x;
    u_cross.array[2][0] = -u.y;
    u_cross.array[2][1] = u.x;
    u_cross.array[2][2] = 0.0;
    u_cross_squared = multiplying_matrix(u_cross, u_cross);
    result = transf_ma(theta, u_cross, u_cross_squared);
    return (result);
}


void    create_cylinder(t_cylinder *cy)
{
        cy->transform_c = identity_matrix();
        // cy->radius = 1;
        // cy->material = material();
        // cy->center = point(0,0,0);
        cy->minimum = -1;
        cy->maximum = 1;
        cy->closed =1;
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
        cy->transform_c = rodrigues_formula(cy->direction, vector(0,1,0));
        cy->transform_c = multiplying_matrix(scaling(cy->radius / 2.0, cy->height, cy->radius / 2.0), cy->transform_c);
        cy->transform_c = multiplying_matrix(translation(cy->center.x, cy->center.y, cy->center.z), cy->transform_c);
        // cy->transform_c = multiplying_matrix(translation(cy->center.x, cy->center.y, cy->center.z), cy->transform_c);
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

