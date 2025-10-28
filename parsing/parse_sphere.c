/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_sphere.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: machaouk <marvin@42.fr>                    #+#  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025-10-28 17:12:32 by machaouk          #+#    #+#             */
/*   Updated: 2025-10-28 17:12:32 by machaouk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../header.h"

bool	sp_components(t_data *d, char **arr, t_sphere *sp, int lenght)
{
	t_matrix	trans;
	t_matrix	scal;

	ft_memset(sp, 0, sizeof(t_sphere));
	if (!parse_point(arr[0], &sp->center))
		return (print_error("Invalid coordinate for 'sp'\n"), false);
	if (!parse_double(arr[1], &sp->radius)
		|| sp->radius < 0.1 || sp->radius > 1000.0)
		return (print_error("Invalid diameter for 'sp'\n"), false);
	sp->radius = sp->radius / 2;
	sp->material = material();
	if (!parse_color(arr[2], &sp->material.color))
		return (print_error("colors must be in [0,255] for 'sp'\n"), false);
	lenght = 3;
	while (arr[lenght])
	{
		if (!parse_extra_args(d, arr[lenght], sp, SPHERE))
			return (false);
		lenght++;
	}
	trans = translation(sp->center.x, sp->center.y, sp->center.z);
	scal = scaling(sp->radius, sp->radius, sp->radius);
	sp->transform_s = multiplying_matrix(trans, scal);
	sp->valid = true;
	return (true);
}

bool	fill_sphere(t_data *d, char *line)
{
	t_sphere	sp;
	char		**arr;
	int			lenght;
	int			i;

	i = 0;
	if (d->world.count >= MAX_OBJECTS)
		return (print_error("Too many objects\n"), false);
	while (ft_isspace(line[i]))
		i++;
	arr = ft_split(line + i, ' ', &lenght);
	ft_malloc(0, 1, arr, free_arr);
	if (!arr || lenght < 3)
		return (print_error("Invalid params for element: 'sp'\n"), false);
	if (!sp_components(d, arr, &sp, lenght))
		return (false);
	add_world(d, &sp, SPHERE);
	return (true);
}
