/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_light.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: machaouk <marvin@42.fr>                    #+#  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025-10-28 16:55:57 by machaouk          #+#    #+#             */
/*   Updated: 2025-10-28 16:55:57 by machaouk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../header.h"

bool	l_components(char **arr, t_data *d)
{
	t_tuple		p;
	t_color		color;
	double		ratio;

	if (!parse_point(arr[0], &p))
		return (print_error("Invalid coordinate for 'L'\n"), false);
	if (!parse_double(arr[1], &ratio) || ratio < 0.0 || ratio > 1.0)
		return (print_error("ratio must be in [0,1] for 'L'\n"), false);
	if (!parse_color(arr[2], &color))
		return (print_error("colors must be in [0,255] for 'L'\n"), false);
	color = multiply_color(color, ratio);
	d->world.light[d->world.light_count] = point_light(p, color);
	d->world.light_count++;
	return (true);
}

bool	fill_light(t_data *d, char *line)
{
	char	**arr;
	int		lenght;
	int		i;

	i = 0;
	if (d->world.light_count >= MAX_LIGHTS)
		return (print_error("Too many lights\n"), false);
	while (ft_isspace(line[i]))
		i++;
	arr = ft_split(line + i, ' ', &lenght);
	ft_malloc(0, 1, arr, free_arr);
	if (!arr || lenght != 3)
		return (print_error("Invalid params for element: 'L'\n"), false);
	if (!l_components(arr, d))
		return (false);
	return (true);
}

bool	a_components(char **arr, t_color *color, double *ratio)
{
	if (!parse_double(arr[0], ratio) || *ratio < 0.0 || *ratio > 1.0)
		return (print_error("ratio must be in [0,1] for 'A'\n"), false);
	if (!parse_color(arr[1], color))
		return (print_error("colors must be in [0,255] for 'A'\n"), false);
	return (true);
}

bool	fill_ambient(t_data *d, char *line)
{
	t_color		color;
	double		ratio;
	char		**arr;
	int			lenght;
	int			i;

	if (!d->world.ambient_count)
	{
		i = 0;
		while (ft_isspace(line[i]))
			i++;
		arr = ft_split(line + i, ' ', &lenght);
		ft_malloc(0, 1, arr, free_arr);
		if (!arr || lenght != 2)
			return (print_error("Invalid params for element: 'A'\n"), false);
		if (!a_components(arr, &color, &ratio))
			return (false);
		d->world.ambient = multiply_color(color, ratio);
		d->world.ambient_count++;
	}
	else
		return (print_error("Only one ambient light allowed\n"), false);
	return (true);
}
