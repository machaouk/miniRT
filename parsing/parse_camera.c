/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_camera.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: machaouk <marvin@42.fr>                    #+#  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025-10-28 16:00:07 by machaouk          #+#    #+#             */
/*   Updated: 2025-10-28 16:00:07 by machaouk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../header.h"

bool	c_components(char **arr, t_tuple *fr, t_tuple *dr, t_data *d)
{
	double	fov;

	if (!parse_point(arr[0], fr))
		return (print_error("Invalid coordinate for 'C'\n"), false);
	if (!parse_vector(arr[1], dr))
		return (print_error("Orientation must be in [-1,1] for 'C'\n"), false);
	if (!parse_double(arr[2], &fov) || fov < 0.0 || fov > 180.0)
		return (print_error("FOV must be in [0,180] for 'C'\n"), false);
	d->world.camera = camera(fov);
	return (true);
}

t_matrix	c_matrix(t_tuple left, t_tuple true_up, t_tuple forward)
{
	t_matrix	orientation;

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

t_matrix	view_transform(t_data *d, t_tuple from, t_tuple direction)
{
	t_tuple		forward;
	t_tuple		upn;
	t_tuple		left;
	t_matrix	orientation;
	t_matrix	v;

	d->world.camera.direction = direction;
	d->world.camera.point = from;
	forward = normalize(direction);
	if (magnitude(cross(direction, vector(0, 1, 0))) != 0)
		upn = normalize(vector(0, 1, 0));
	else if (magnitude(cross(direction, vector(1, 0, 0))) != 0)
		upn = normalize(vector(0, 0, 1));
	else
		upn = normalize(vector(1, 0, 0));
	left = cross(forward, upn);
	left = normalize(left);
	upn = cross(left, forward);
	orientation = c_matrix(left, upn, forward);
	v = multiplying_matrix(orientation, translation(-from.x, -from.y, -from.z));
	return (v);
}

bool	fill_camera(t_data *d, char *line)
{
	t_tuple		from;
	t_tuple		direction;
	char		**arr;
	int			lenght;
	int			i;

	if (!d->world.camera_count)
	{
		i = 0;
		while (ft_isspace(line[i]))
			i++;
		arr = ft_split(line + i, ' ', &lenght);
		ft_malloc(0, 1, arr, free_arr);
		if (!arr || lenght != 3)
			return (print_error("Invalid params for element: 'C'\n"), false);
		if (!c_components(arr, &from, &direction, d))
			return (false);
		d->world.camera.transform_c = view_transform(d, from, direction);
		d->world.camera_count++;
	}
	else
		return (print_error("Only one camera allowed\n"), false);
	return (true);
}
