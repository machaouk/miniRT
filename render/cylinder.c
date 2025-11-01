/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cylinder.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zelgharb <zelgharb@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/28 22:28:28 by zelgharb          #+#    #+#             */
/*   Updated: 2025/10/28 22:28:28 by zelgharb         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../header.h"

t_tuple	local_normal(t_cylinder cyl, t_tuple point)
{
	t_tuple	normal;
	t_tuple	norm;

	(void)cyl;
	normal = vector(point.x, 0, point.z);
	norm = normalize(normal);
	return (norm);
}

int	check_cap(t_ray r, double t)
{
	double	x;
	double	z;

	x = r.origin.x + t * r.direction.x;
	z = r.origin.z + t * r.direction.z;
	if ((x * x + z * z) <= 1)
		return (1);
	return (0);
}

t_intersections	intersect_caps(t_cylinder cyl, t_ray r, t_intersections xs)
{
	t_object	cyl_obj;
	double		t;

	cyl_obj.type = CYLINDER;
	cyl_obj.shape.cyl = cyl;
	if (cyl.closed == false || fabs(r.direction.y) < EPSILON)
		return (xs);
	t = (cyl.minimum - r.origin.y) / r.direction.y;
	if (check_cap(r, t))
	{
		xs.items[xs.count] = ff_intersection(t, cyl_obj);
		xs.count++;
		xs.valid = true;
	}
	t = (cyl.maximum - r.origin.y) / r.direction.y;
	if (check_cap(r, t))
	{
		xs.items[xs.count] = ff_intersection(t, cyl_obj);
		xs.count++;
		xs.valid = true;
	}
	return (xs);
}

t_tuple	local_normal_at(t_cylinder cyl, t_tuple point)
{
	double	dist;

	dist = point.x * point.x + point.z * point.z;
	if (dist < 1)
	{
		if (point.y >= (cyl.maximum - EPSILON))
			return (vector(0, 1, 0));
		else if (point.y <= (cyl.minimum + EPSILON))
			return (vector(0, -1, 0));
	}
	return (local_normal(cyl, point));
}

t_object	cylinder_obj(t_cylinder cyl)
{
	t_object	obj;

	obj.type = CYLINDER;
	obj.shape.cyl = cyl;
	return (obj);
}
