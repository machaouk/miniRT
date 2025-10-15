#include "../header.h"

bool    ft_message(char *msg, char c)
{
        write(2, "Error\nminiRT: ", 14);
        write(2, msg, ft_strlen(msg));
        write(2, &c, 1);
        write(2, "'\n", 2);
        return (false);
}


bool    validate_numbers(char *line, int i)
{
        printf("                //%s//\n", line);
        while(ft_isspace(line[i]))
                        i++;
        while(line[i] != '\0' && line[i] != '\n')
        {
                if((line[i] == '-' || line[i] == '+'))
                {
                        if(!ft_isdigit(line[i + 1]) || ft_isdigit(line[i - 1]) || line[i - 1] == '.')
                                return (ft_message("Invalid position of: '", line[i]));
                        i++;
                }
                while(ft_isdigit(line[i]))
                        i++;
                while((line[i] == '.' || line[i] == ','))
                {
                        if(!ft_isdigit(line[i - 1]))
                                return (ft_message("Invalid position of: '", line[i]));
                        if((line[i] == '.' && !ft_isdigit(line[i + 1]))
                        || (line[i] == ',' && (!ft_isdigit(line[i + 1]) 
                                && line[i + 1] != '-' && line[i + 1] != '+')))
                                return (ft_message("Invalid position of: '", line[i]));
                        i++;
                        printf("i = %c\n", line[i]);
                        while(ft_isdigit(line[i]))
                                i++;
                        printf("i = %c\n", line[i]);
                }
                 printf("-------------out '%c'\n", line[i]);
                //  i++;
                // else
                //         return (ft_message("Invalid numbers identifier: '", line[i]));
        }
        // validate_numbers(line, i);
        return (true);
}

bool    validate_identifiers(char *line, int *i)
{
        if(line[*i] == 'A' || line[*i] == 'C' || line[*i] == 'L')
                return (true);
        else if((line[*i] == 's' && line[*i + 1] == 'p') || (line[*i] == 'p' && line[*i + 1] == 'l')
                || (line[*i] == 'c' && line[*i + 1] == 'y'))
        {
                (*i)++;
                return (true);
        }
        else
                return (ft_message("Invalid element identifier: '", line[*i]));
        return (true);
}

bool    validate_input(char *line)
{
        int     i;

        i = 0;
        while(ft_isspace(line[i]))
                i++;
        if(!ft_isalpha(line[i]) && line[i] != '\0' && line[i] != '\n')
        {
                print_error("Invalid start of line\n");
                return (false);
        }
        if(line[i] != '\0' && line[i] != '\n' && !validate_identifiers(line, &i))
                return (false);
        i++;
        if(line[i] != '\0' && line[i] != '\n' && !validate_numbers(line, i))
                return (false);
        return (true);
}


int     ft_isspecial(int c)
{
        if(c == '-' || c == '+' || c == '.' || c == ',')
                return (1);
        return (0);
}

bool    check_line(char *line)
{
        int     i;

        i = 0;
        while(line[i] != '\0')
        {
                if(!ft_isalnum(line[i]) && !ft_isspace(line[i])
                        && !ft_isspecial(line[i]) && line[i] != '\n')
                {
                        write(2, "Error\nminiRT: Unknown identifier: '", 35);
                        write(2, &line[i], 1);
                        write(2, "'\n", 2);
                        return (false);
                }
                i++;
        }
        if(!validate_input(line))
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
                // printf("<<%s>>------%d\n",line, i);
                i++;
               if(!check_line(line))
               {
                        free(line);
                        ft_destroy(data, NULL);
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