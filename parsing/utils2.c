/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils2.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: machaouk <marvin@42.fr>                    #+#  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025-10-28 17:58:48 by machaouk          #+#    #+#             */
/*   Updated: 2025-10-28 17:58:48 by machaouk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../header.h"

bool	parse_vector(char *str, t_tuple *conter)
{
	char	**arr;
	int		lenght;
	bool	flag;

	lenght = 0;
	flag = true;
	arr = ft_split(str, ',', &lenght);
	ft_malloc(0, 1, arr, free_arr);
	if (!arr || lenght != 3)
		return (false);
	(*conter).x = ft_atof(arr[0], &flag);
	if (!flag || (*conter).x < -1.0 || (*conter).x > 1.0)
		return (false);
	(*conter).y = ft_atof(arr[1], &flag);
	if (!flag || (*conter).y < -1.0 || (*conter).y > 1.0)
		return (false);
	(*conter).z = ft_atof(arr[2], &flag);
	if (!flag || (*conter).z < -1.0 || (*conter).z > 1.0)
		return (false);
	(*conter).w = 0;
	*conter = vector((*conter).x, (*conter).y, (*conter).z);
	*conter = normalize(*conter);
	return (true);
}

bool	parse_point(char *str, t_tuple *conter)
{
	char	**arr;
	int		lenght;
	bool	flag;

	lenght = 0;
	flag = true;
	arr = ft_split(str, ',', &lenght);
	ft_malloc(0, 1, arr, free_arr);
	if (!arr || lenght != 3)
		return (false);
	(*conter).x = ft_atof(arr[0], &flag);
	if (!flag)
		return (false);
	(*conter).y = ft_atof(arr[1], &flag);
	if (!flag)
		return (false);
	(*conter).z = ft_atof(arr[2], &flag);
	if (!flag)
		return (false);
	(*conter).w = 1;
	*conter = point((*conter).x, (*conter).y, (*conter).z);
	return (true);
}

bool	parse_double(char *str, double *nbr)
{
	bool	flag;

	flag = true;
	*nbr = ft_atof(str, &flag);
	if (!flag)
		return (false);
	return (true);
}

bool	parse_color(char *str, t_color *color)
{
	char	**arr;
	int		lenght;
	bool	flag;

	lenght = 0;
	flag = true;
	arr = ft_split(str, ',', &lenght);
	ft_malloc(0, 1, arr, free_arr);
	if (!arr || lenght != 3)
		return (false);
	(*color).red = ft_atof(arr[0], &flag);
	if (!flag || (*color).red < 0.0 || (*color).red > 255)
		return (false);
	(*color).red = (*color).red / 255.0;
	(*color).green = ft_atof(arr[1], &flag);
	if (!flag || (*color).green < 0.0 || (*color).green > 255)
		return (false);
	(*color).green = (*color).green / 255.0;
	(*color).blue = ft_atof(arr[2], &flag);
	if (!flag || (*color).blue < 0.0 || (*color).blue > 255)
		return (false);
	(*color).blue = (*color).blue / 255.0;
	return (true);
}

void	print_tuple(const char *label, t_tuple t)
{
	printf("%s(%.2f, %.2f, %.2f)\n", label, t.x, t.y, t.z);
}
