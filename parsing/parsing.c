#include "../header.h"

bool    validate_identifiers(t_data *d, char *line, int i)
{
        if(line[i] == 'A')
                return (fill_ambient(d, line + i + 1));
        if(line[i] == 'C')
                return (fill_camera(d, line + i + 1));
        else if(line[i] == 'L')
                return (fill_light(d, line + i + 1));
        else if(line[i] == 's' && line[i + 1] == 'p')
                return (fill_sphere(d, line + i + 2));
        else if(line[i] == 'p' && line[i + 1] == 'l')
                return (fill_plane(d, line + i + 2));
        else if(line[i] == 'c' && line[i + 1] == 'y')
                return (fill_cylinder(d, line + i + 2));
        else if(line[i] == 'c' && line[i + 1] == 'o')
                return (fill_cone(d, line + i + 2));
        else
                return (ft_msg("Invalid element identifier: '", line[i]));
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
        if(line[i] != '\0' && line[i] != '\n' && !validate_identifiers(d, line, i))
                return (false);
        return (true);
}


bool    check_line(t_data *d, char *line)
{
        // int     i;

        // i = 0;
        // while(line[i] != '\0')
        // {
        //         if(!ft_isalnumm(line[i]) && !ft_isspace(line[i])
        //                 && !ft_isspecial(line[i]) && line[i] != '\n')
        //                 return (ft_msg("Unknown identifier: '", line[i]));
        //         i++;
        // }
        if(!validate_input(d, line))
                return (false);
        return (true);
}


void	check_map(t_data *data)
{
        char    *line;

	if (data->fd < 0)
		ft_destroy(data, "Error\nCan't open the file!\n");
        data->world.valid = true;
        data->world.count = 0;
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
               free(line);
               line = get_next_line(data->fd);
        }
}

void	parse_data(t_data *data, int argc, char **argv)
{
	int	len;

	if (argc == 2)
	{
                data->fd = open(argv[1], O_RDONLY);
		if (data->fd < 0)
			ft_destroy(NULL, "No such file\n");
		len = ft_strlen(argv[1]);
		if (ft_strcmp(argv[1] + (len - 3), ".rt") != 0)
			ft_destroy(data, "Wrong extension\n");
	}
	else
		ft_destroy(data, "Usage: ./minirt Scene.rt\n");
        check_map(data);
        if(data->world.light_count <= 0 || data->world.camera_count <= 0 
                || data->world.ambient_count <= 0 || data->world.count <= 0)
                ft_destroy(data, "Mandatory element missing\n");
}
