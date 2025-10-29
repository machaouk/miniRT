/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tuple.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zelgharb <zelgharb@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/28 23:58:01 by zelgharb          #+#    #+#             */
/*   Updated: 2025/10/29 00:00:48 by zelgharb         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../header.h"

t_tuple	point(double x, double y, double z)
{
	t_tuple	t;

	t.x = x;
	t.y = y;
	t.z = z;
	t.w = 1.0;
	return (t);
}

t_tuple	vector(double x, double y, double z)
{
	t_tuple	t;

	t.x = x;
	t.y = y;
	t.z = z;
	t.w = 0.0;
	return (t);
}

bool	scalars_equal(double a, double b)
{
	if (fabs(a - b) < EPSILON)
		return (true);
	else
		return (false);
}

t_tuple	subtract_tuples(t_tuple p2, t_tuple p1)
{
	t_tuple	v;

	v.x = p2.x - p1.x;
	v.y = p2.y - p1.y;
	v.z = p2.z - p1.z;
	v.w = p2.w - p1.w;
	return (v);
}

t_tuple	adding_tuples(t_tuple p2, t_tuple p1)
{
	t_tuple	v;

	v.x = p1.x + p2.x;
	v.y = p1.y + p2.y;
	v.z = p1.z + p2.z;
	v.w = p1.w + p2.w;
	return (v);
}
