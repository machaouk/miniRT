#include "../header.h"

bool    validate_numbers(char *line)
{
        int     i;

        i = 0;
        if(line[i] == '-')
        {
                if(!ft_isdigit(line[i + 1]))
                        return (false);
                i++;
        }
        while(ft_isdigit(line[i]))
                i++;
        if(line[i] == '.')
        {
                if(!ft_isdigit(line[i + 1]))
                        return (false);
                i++;
                while(ft_isdigit(line[i]))
                        i++;
        }
        if(line[i] != '\0' && line[i] != '\n')
                return (false);
        return (true);
}

double  ft_atof_utl(char *str, bool *flag, int integer, int sign)
{
        double     result;
        double     fractional;
        double          ten;
        int             i;

        i = 0;
        ten = 10.0;
        result = 0.0;
        fractional = 0.0;
        while(ft_isdigit(str[i]))
        {
                fractional += (str[i] - '0') / ten;
                ten *= 10;
                i++;
        }
        if(str[i] != '\0' && str[i] != '\n')
        {
                *flag = false;
                return (result);
        }
        result = sign *(integer + fractional);
        return (result);
}

double  ft_atof(char *str, bool *flag)
{
        int     integer;
        int     sign;
        int     i;

        i = 0;
        sign = 1;
        *flag = true;
        if(!validate_numbers(str))
        {
                *flag = false;
                return (0.0);
        }
        if(str[i] == '-')
        {
                sign *= -1;
                i++;
        }
        integer = ft_atoi(str + i);
        if(integer < 0)
        {
                *flag = false;
                return (0.0);
        }
        while(ft_isdigit(str[i]))
                i++;
        return (ft_atof_utl(str + i + 1, flag, integer, sign));
}

bool    valid_value(double f, char hint)
{
        if(hint == 'f')
        {
                if(f < 0 || f > 180)
                        return (false);
        }
        else if(hint == 'd')
        {
                if(f < -1 || f > 1)
                        return (false);
        }
        return (true);
}

bool    switch_tuples(char **str, t_tuple *t, double *fov, char hint)
{
        bool    flag;

        flag = true;
        if(hint == 'f')
        {
                *fov = ft_atof(str[0], &flag);
                if(!flag || !valid_value(*fov, hint))
                        return (false);       
        }
        else
        {
                (*t).x = ft_atof(str[0], &flag);
                if(!flag || !valid_value((*t).x, hint))
                        return (false);
                (*t).y = ft_atof(str[1], &flag);
                if(!flag || !valid_value((*t).y, hint))
                        return (false);
                (*t).z = ft_atof(str[2], &flag);
                if(!flag || !valid_value((*t).z, hint))
                        return (false);
                (*t).w = 1;
        }
        return (true);    
}

bool    c_components(char **arr, t_tuple *fr, t_tuple *dr, double *fv)
{
        char    **from;
        char    **up;
        char    **fov;
        int     lenght;

        lenght = 0;
        from = ft_split(arr[0], ',', &lenght);
        ft_malloc(0, 1, from, free_arr);
        if(!from || lenght != 3 || !switch_tuples(from, fr, fv, 'r'))
                return (print_error("Invalid coordinate for 'C'\n"), false);
        up = ft_split(arr[1], ',', &lenght);
        ft_malloc(0, 1, up, free_arr);
        if(!up || lenght != 3 || !switch_tuples(up, dr, fv, 'd'))
                return (print_error("Orientation must be in [-1,1] for 'C'\n"), false);
        fov = ft_split(arr[2], ',', &lenght);
        ft_malloc(0, 1, fov, free);
        if(!fov || lenght != 1 || !switch_tuples(fov, dr, fv, 'f'))
                 return (print_error("FOV must be in [0,180] for 'C'\n"), false);
        *fr = point((*fr).x, (*fr).y, (*fr).z);
        *dr = vector((*dr).x, (*dr).y, (*dr).z);

        print_tuple("C point",*fr);
        print_tuple("C direction", *dr);
        printf("C fov %f\n", *fv);
        return (true);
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
                        return (ft_msg("Invalid params for element: '", line[i]));
                if(!c_components(arr, &from, &direction, &fov))
                        return (false);
                d->world.camera = camera(fov);
                d->world.camera.transform_c =  view_transform(from, direction);
                d->world.camera_count++;
        }
        else
                return (print_error("Only one camera needed\n"), false);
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

t_matrix        view_transform(t_tuple from, t_tuple direction)
{
        t_tuple forward;
        t_tuple upn;
        t_tuple left;
        t_tuple true_up;
        t_matrix        orientation;
        t_matrix        v;

        forward = normalize(direction);
        if(scalars_equal(forward.x, 0.0) && scalars_equal(forward.z, 0.0))
                upn = normalize(vector(0, 0, 1));
        else
                upn = normalize(vector(0, 1, 0));
        left = cross(forward, upn);
        true_up = cross(left, forward);
        orientation = c_matrix(left, true_up, forward);
        v = multiplying_matrix(orientation, translation(-from.x, -from.y, -from.z));
        return (v);
}
