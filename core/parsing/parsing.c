#include "../header.h"

int     ft_isspecial(int c)
{
        if(c == '-' || c == '+' || c == '.' || c == ',')
                return (1);
        return (0);
}

bool    check_line(char *line)
{
        int     i;
        int     len;

        i = 0;
        len = ft_strlen(line);
        while(i < len)
        {
                if(ft_isalnum(line[i]) || ft_isspace(line[i])
                        || ft_isspecial(line[i]))
                        i++;
                else
                {
                        printf("Error\nUnknown identifier: '%c'\n", line[i]);
                        return (false);
                }
        }
        return (true);
}

void	check_map(t_data *data)
{
        char    *line;

        data->fd = -1;
	data->fd = open(data->path, O_RDONLY);
	ft_free((void **)&data->path);
	if (data->fd < 0)
		ft_msg_destroy(data, "Error\nCan't open the file!\n");
        line = get_next_line(data->fd);
        while(line != NULL)
        {
               if(!check_line(line))
               {
                        free(line);
                        ft_msg_destroy(data, NULL);
               }
               free(line);
               line = get_next_line(data->fd);
        }
}

void	check_path(t_data *d, int argc, char *argv[])
{
	int	len;

	if (argc == 2)
	{
		if (open(argv[1], O_RDONLY) < 0)
			ft_message("The file doesn't exist yet.\n");
		len = ft_strlen(argv[1]);
		if (ft_strcmp(argv[1] + (len - 3), ".rt") != 0)
			ft_message("Wrong extension\n");
		d->path = ft_strdup(argv[1]);
	}
	else
		ft_message("Usage: ./minirt Scene.rt\n");
}

bool    parse_data(t_data *data, int argc, char **argv)
{
        check_path(data, argc, argv);
        check_map(data);
        return (true);
}