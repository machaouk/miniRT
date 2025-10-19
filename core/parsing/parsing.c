#include "../header.h"

bool    ft_msg(char *msg, char c)
{
        write(2, "Error\nminiRT: ", 14);
        write(2, msg, ft_strlen(msg));
        write(2, &c, 1);
        write(2, "'\n", 2);
        return (false);
}



// fill_object_data() – for objects

// fill_light_data() – for lights



bool    fill_data(t_data *d, char *line, int i)
{
        printf("---------------------------------------------------\n");
        if(line[i] == 'A')
                return (fill_ambient(d, line + i));
        if(line[i] == 'C')
                return (fill_camera(d, line + i));
        else if(line[i] == 'L')
                return (fill_light(d, line + i));
        else if(line[i] == 's' && line[i + 1] == 'p')
                return (fill_sphere(d, line + i + 1));
        else if(line[i] == 'p' && line[i + 1] == 'l')
                return (fill_plane(d, line + i + 1));
        // else if(line[i] == 'c' && line[i + 1] == 'y')
        //         return (fill_cylider(d, line + i + 1, 'c'));
        return (true);
}


bool    validate_identifiers(t_data *d, char *line, int *i)
{
        if((line[*i] == 'A' || line[*i] == 'C' || line[*i] == 'L'))
        {
                return (fill_data(d, line, *i));
                // return (true);
        }
        else if((line[*i] == 's' && line[*i + 1] == 'p') || (line[*i] == 'p' && line[*i + 1] == 'l')
                || (line[*i] == 'c' && line[*i + 1] == 'y'))
        {
                return (fill_data(d, line, *i));
                // (*i)++;
                // return (true);
        }
        else
                return (ft_msg("Invalid element identifier: '", line[*i]));
        return (true);
}

bool    validate_input(t_data *d,char *line)
{
        int     i;

        i = 0;
        while(ft_isspace(line[i]))
                i++;
        if(!ft_isalpha(line[i]) && line[i] != '\0' && line[i] != '\n')
        {
                return (ft_msg("Invalid start of line: '", line[i]));
        }
        if(line[i] != '\0' && line[i] != '\n' && !validate_identifiers(d, line, &i))
                return (false);
        // i++;
        // if(line[i] != '\0' && line[i] != '\n' && !validate_numbers(line, i))
        //         return (false);
        return (true);
}


bool    check_line(t_data *d, char *line)
{
        int     i;

        i = 0;
        while(line[i] != '\0')
        {
                if(!ft_isalnumm(line[i]) && !ft_isspace(line[i])
                        && !ft_isspecial(line[i]) && line[i] != '\n')
                        return (ft_msg("Unknown identifier: '", line[i]));
                i++;
        }
        if(!validate_input(d, line))
                return (false);
        return (true);
}


void	check_map(t_data *data)
{
        char    *line;

	if (data->fd < 0)
		ft_destroy(data, "Error\nCan't open the file!\n");
        line = get_next_line(data->fd);
        int i = 0;
        while(line != NULL)
        {
                i++;
               if(!check_line(data, line))
               {
                        free(line);
                        ft_destroy(data, NULL);
               }
        //        if(!fill_data(line))
        //        {
        //                 free(line);
        //                 ft_destroy(data, NULL);
        //        }
               free(line);
               line = get_next_line(data->fd);
        }
}

void	check_path(t_data *d, int argc, char *argv[])
{
	int	len;

	if (argc == 2)
	{
                d->fd = open(argv[1], O_RDONLY);
		if (d->fd < 0)
			ft_destroy(NULL, argv[1]);
		len = ft_strlen(argv[1]);
		if (ft_strcmp(argv[1] + (len - 3), ".rt") != 0)
			ft_destroy(d, "Wrong extension\n");
	}
	else
		ft_destroy(d, "Usage: ./minirt Scene.rt\n");
}

bool    parse_data(t_data *data, int argc, char **argv)
{
        check_path(data, argc, argv);
        check_map(data);
        return (true);
}