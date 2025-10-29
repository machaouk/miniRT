/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sphere.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: machaouk <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/29 12:49:45 by machaouk          #+#    #+#             */
/*   Updated: 2025/10/29 15:52:05 by machaouk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../header.h"

t_ray	creat_ray(t_tuple p, t_tuple v)
{
	t_ray	r;

	r.origin = point(p.x, p.y, p.z);
	r.direction = normalize(vector(v.x, v.y, v.z));
	r.valid = true;
	return (r);
}

t_tuple	position(t_ray r, double t)
{
	t_tuple	p;
	t_tuple	m;

	m = multiply_scalar(r.direction, t);
	p = adding_tuples(r.origin, m);
	return (p);
}

t_intersection	ff_intersection(double t, t_object obj)
{
	t_intersection	i;

	i.object = obj;
	i.t = t;
	i.valid = true;
	return (i);
}

t_intersection	hit(t_intersections xs)
{
	t_intersection	i;
	int				j;

	i.valid = false;
	i.t = 0.0;
	if (!xs.valid || xs.count == 0)
		return (i);
	j = 0;
	while (j < xs.count && j < MAX_INTERSECTIONS)
	{
		if (xs.items[j].t > 0)
			return (xs.items[j]);
		j++;
	}
	return (i);
}

t_ray	transform(t_ray r, t_matrix m)
{
	t_ray	r2;

	r2.origin = multi_matrix_tuple(m, r.origin);
	r2.direction = multi_matrix_tuple(m, r.direction);
	r2.valid = true;
	return (r2);
}
