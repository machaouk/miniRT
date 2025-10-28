/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_atof.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: machaouk <marvin@42.fr>                    #+#  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025-10-28 15:29:09 by machaouk          #+#    #+#             */
/*   Updated: 2025-10-28 15:29:09 by machaouk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../header.h"

bool	validate_numbers(char *line)
{
	int	i;

	i = 0;
	if (line[i] == '-')
	{
		if (!ft_isdigit(line[i + 1]))
			return (false);
		i++;
	}
	while (ft_isdigit(line[i]))
		i++;
	if (line[i] == '.')
	{
		if (!ft_isdigit(line[i + 1]))
			return (false);
		i++;
		while (ft_isdigit(line[i]))
			i++;
	}
	if (line[i] != '\0' && line[i] != '\n')
		return (false);
	return (true);
}

double	ft_atof_utl(char *str, bool *flag, int integer, int sign)
{
	double	result;
	double	fractional;
	double	ten;
	int		i;

	i = 0;
	ten = 10.0;
	result = 0.0;
	fractional = 0.0;
	while (ft_isdigit(str[i]))
	{
		fractional += (str[i] - '0') / ten;
		ten *= 10;
		i++;
	}
	if (str[i] != '\0' && str[i] != '\n')
		return (result);
	*flag = true;
	result = sign *(integer + fractional);
	return (result);
}

double	ft_atof(char *str, bool *flag)
{
	int	integer;
	int	sign;
	int	i;

	i = 0;
	sign = 1;
	*flag = false;
	if (!validate_numbers(str))
		return (0.0);
	if (str[i] == '-')
	{
		sign *= -1;
		i++;
	}
	integer = ft_atoi(str + i);
	if (integer < 0)
		return (0.0);
	while (ft_isdigit(str[i]))
		i++;
	if (str[i] == '\0')
	{
		*flag = true;
		return (integer * sign);
	}
	return (ft_atof_utl(str + i + 1, flag, integer, sign));
}

void	free_arr(void *ptr)
{
	int		i;
	char	**str;

	str = (char **)ptr;
	i = 0;
	while (str[i])
	{
		free(str[i]);
		i++;
	}
	free(str);
}

void	ft_free(void **s)
{
	if (s && *s)
	{
		free(*s);
		*s = NULL;
	}
}
