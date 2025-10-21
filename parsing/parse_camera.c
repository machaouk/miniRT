#include "../header.h"


bool    c_components(char **arr, t_tuple *fr, t_tuple *dr, double *fv)
{
        char    **from;
        char    **up;
        char    **fov;
        int     lenght;

        lenght = 0;
        from = ft_split(arr[0], ',', &lenght);
        ft_malloc(0, 1, from, free_arr);
        if(!from || lenght != 3 || !switch_tuples(from, fr, NULL, 'r'))
                return (print_error("Invalid coordinate for 'C'\n"), false);
        up = ft_split(arr[1], ',', &lenght);
        ft_malloc(0, 1, up, free_arr);
        if(!up || lenght != 3 || !switch_tuples(up, dr, NULL, 'd'))
                return (print_error("Orientation must be in [-1,1] for 'C'\n"), false);
        fov = ft_split(arr[2], ',', &lenght);
        ft_malloc(0, 1, fov, free_arr);
        if(!fov || lenght != 1 || !switch_tuples(fov, NULL, fv, 'f'))
                 return (print_error("FOV must be in [0,180] for 'C'\n"), false);
        *fr = point((*fr).x, (*fr).y, (*fr).z);
        *dr = vector((*dr).x, (*dr).y, (*dr).z);

        // print_tuple("C point",*fr);
        // print_tuple("C direction", *dr);
        // printf("C fov %f\n", *fv);
        return (true);
}

t_matrix        c_matrix(t_tuple left, t_tuple true_up, t_tuple forward)
{
        t_matrix        orientation;

        orientation = create_matrix(4, 4);
        orientation.array[0][0] = left.x;
        orientation.array[0][1] = left.y;
        orientation.array[0][2] = left.z;
        orientation.array[1][0] = true_up.x;
        orientation.array[1][1] = true_up.y; 
        orientation.array[1][2] = true_up.z;
        orientation.array[2][0] = -forward.x;
        orientation.array[2][1] = -forward.y;
        orientation.array[2][2] = -forward.z;
        orientation.array[3][3] = 1.0;
        return (orientation);
}

t_matrix        view_transform(t_data *d, t_tuple from, t_tuple direction)
{
        t_tuple forward;
        t_tuple upn;
        t_tuple left;
        t_tuple true_up;
        t_matrix        orientation;
        t_matrix        v;

        d->world.camera.direction = direction;
        d->world.camera.point = from;
        forward = normalize(direction);
        if(magnitude(cross(direction, vector(0, 1, 0))) != 0)
                upn = normalize(vector(0, 1, 0));
        else if(magnitude(cross(direction, vector(1, 0, 0))) != 0)
                upn = normalize(vector(0, 0, 1));
        else
                upn = normalize(vector(1, 0, 0));
        left = cross(forward, upn);
        left = normalize(left);
        true_up = cross(left, forward);
        orientation = c_matrix(left, true_up, forward);
        v = multiplying_matrix(orientation, translation(-from.x, -from.y, -from.z));
        return (v);
}


bool    fill_camera(t_data *d, char *line)
{
        t_tuple from;
        t_tuple direction;
        double  fov;
        char    **arr;
        int     lenght;
        int     i;

        if(!d->world.camera_count)
        {
                i = 0;
                while(ft_isspace(line[i]))
                        i++;
                arr = ft_split(line + 1, ' ', &lenght);
                ft_malloc(0, 1, arr, free_arr);
                if(!arr || lenght != 3)
                        return (print_error("Invalid params for element: 'C'\n"), false);
                if(!c_components(arr, &from, &direction, &fov))
                        return (false);
                d->world.camera = camera(fov);
                d->world.camera.transform_c =  view_transform(d, from, direction);
                d->world.camera_count++;
        }
        else
                return (print_error("Only one camera allowed\n"), false);
        return (true);
}
