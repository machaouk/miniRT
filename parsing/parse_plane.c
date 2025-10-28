/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_plane.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: machaouk <marvin@42.fr>                    #+#  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025-10-28 17:04:22 by machaouk          #+#    #+#             */
/*   Updated: 2025-10-28 17:04:22 by machaouk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../header.h"

t_matrix	rodrigues_matrix(double angle, t_matrix m, t_matrix mm)
{
	t_matrix	r;
	double		c;
	double		s;
	double		t;

	c = cos(angle);
	s = sin(angle);
	t = 1.0 - c;
	r = identity_matrix();
	r.array[0][0] = 1 + s * m.array[0][0] + t * mm.array[0][0];
	r.array[0][1] = s * m.array[0][1] + t * mm.array[0][1];
	r.array[0][2] = s * m.array[0][2] + t * mm.array[0][2];
	r.array[1][0] = s * m.array[1][0] + t * mm.array[1][0];
	r.array[1][1] = 1 + s * m.array[1][1] + t * mm.array[1][1];
	r.array[1][2] = s * m.array[1][2] + t * mm.array[1][2];
	r.array[2][0] = s * m.array[2][0] + t * mm.array[2][0];
	r.array[2][1] = s * m.array[2][1] + t * mm.array[2][1];
	r.array[2][2] = 1 + s * m.array[2][2] + t * mm.array[2][2];
	return (r);
}

t_matrix	rodrigues_formula(t_tuple old, t_tuple vec)
{
	t_tuple		axis;
	t_matrix	m;
	t_matrix	mm;
	double		angle;

	old = normalize(old);
	axis = cross(old, vec);
	if (scalars_equal(magnitude(axis), 0))
		return (identity_matrix());
	axis = normalize(axis);
	angle = acos(dot_product(old, vec));
	m = create_matrix(4, 4);
	m.array[0][1] = -axis.z;
	m.array[0][2] = axis.y;
	m.array[1][0] = axis.z;
	m.array[1][2] = -axis.x;
	m.array[2][0] = -axis.y;
	m.array[2][1] = axis.x;
	mm = multiplying_matrix(m, m);
	return (rodrigues_matrix(angle, m, mm));
}

void	create_plane(t_plane *pl)
{
	t_tuple		old;
	t_matrix	t;

	pl->valid = true;
	old = normalize(vector(0, 1, 0));
	t = translation(pl->point.x, pl->point.y, pl->point.z);
	if (tuple_equal(pl->normal, old))
		pl->transform_p = t;
	else if (tuple_equal(pl->normal, vector(0, -1, 0)))
		pl->transform_p = multiplying_matrix(t, rotation_x(M_PI));
	else
		pl->transform_p = multiplying_matrix(t,
				rodrigues_formula(old, pl->normal));
}

bool	p_components(t_data *d, char **arr, t_plane *pl)
{
	int	lenght;

	ft_memset(pl, 0, sizeof(t_plane));
	if (!parse_point(arr[0], &pl->point))
		return (print_error("Invalid coordinate for 'pl'\n"), false);
	if (!parse_vector(arr[1], &pl->normal))
		return (print_error("normal vector must be in [-1,1] for 'pl'\n"),
			false);
	pl->material = material();
	if (!parse_color(arr[2], &pl->material.color))
		return (print_error("colors must be in [0,255] for 'pl'\n"), false);
	lenght = 3;
	while (arr[lenght])
	{
		if (!parse_extra_args(d, arr[lenght], pl, PLANE))
			return (false);
		lenght++;
	}
	create_plane(pl);
	return (true);
}

bool	fill_plane(t_data *d, char *line)
{
	t_plane		pl;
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
		return (print_error("Invalid params for element: 'pl'\n"), false);
	if (!p_components(d, arr, &pl))
		return (false);
	add_world(d, &pl, PLANE);
	return (true);
}
