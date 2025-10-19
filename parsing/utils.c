#include "../header.h"

bool    valid_value(double f, char hint)
{
        if(hint == 'f')
        {
                if(f < 0.0 || f > 180.0)
                        return (false);
        }
        else if(hint == 'd')
        {
                if(f < -1.0 || f > 1.0)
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

bool    ft_msg(char *msg, char c)
{
        write(2, "Error\nminiRT: ", 14);
        write(2, msg, ft_strlen(msg));
        write(2, &c, 1);
        write(2, "'\n", 2);
        return (false);
}