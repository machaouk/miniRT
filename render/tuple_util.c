/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tuple_util.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zelgharb <zelgharb@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/28 23:58:50 by zelgharb          #+#    #+#             */
/*   Updated: 2025/10/29 00:00:59 by zelgharb         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../header.h"

double	magnitude(t_tuple v)
{
	double	sum_of_squares;

	sum_of_squares = (v.x * v.x) + (v.y * v.y) + (v.z * v.z);
	return (sqrt(sum_of_squares));
}

t_tuple	normalize(t_tuple v)
{
	double	mag;
	t_tuple	result;

	mag = magnitude(v);
	if (scalars_equal(mag, 0.0))
	{
		result.x = 0.0;
		result.y = 0.0;
		result.z = 0.0;
		result.w = v.w;
		return (result);
	}
	result.x = v.x / mag;
	result.y = v.y / mag;
	result.z = v.z / mag;
	result.w = v.w;
	return (result);
}

double	dot_product(t_tuple a, t_tuple b)
{
	double	dot;

	dot = (a.x * b.x) + (a.y * b.y) + (a.z * b.z) + (a.w * b.w);
	return (dot);
}

t_tuple	cross(t_tuple a, t_tuple b)
{
	t_tuple	result;

	result.x = a.y * b.z - a.z * b.y;
	result.y = a.z * b.x - a.x * b.z;
	result.z = a.x * b.y - a.y * b.x;
	result.w = 0.0;
	return (result);
}

bool	tuple_equal(t_tuple a, t_tuple b)
{
	if (scalars_equal(a.x, b.x) && scalars_equal(a.y, b.y)
		&& scalars_equal(a.z, b.z) && scalars_equal(a.w, b.w))
		return (true);
	else
		return (false);
	return (true);
}
