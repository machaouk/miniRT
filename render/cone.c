/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cone.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zelgharb <zelgharb@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/28 21:57:29 by zelgharb          #+#    #+#             */
/*   Updated: 2025/10/28 21:57:29 by zelgharb         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../header.h"

void	init_xs_cone(t_intersections *xs, t_cone cone)
{
	xs->count = 0;
	xs->items[0].t = 0;
	xs->items[1].t = 0;
	xs->items[0].object.type = CONE;
	xs->items[1].object.type = CONE;
	xs->items[0].object.shape.cone = cone;
	xs->items[1].object.shape.cone = cone;
	xs->items[0].valid = true;
	xs->items[1].valid = true;
	xs->valid = true;
}

bool	check_cap_cone(t_ray r, double t, t_cone cone, double y_cap)
{
	double	x;
	double	z;
	double	radius;

	(void)cone;
	x = r.origin.x + t * r.direction.x;
	z = r.origin.z + t * r.direction.z;
	radius = fabs(y_cap);
	return ((x * x + z * z) <= (radius * radius));
}

t_intersections	intersect_caps_cone(t_cone cone, t_ray r, t_intersections xs)
{
	t_object	cone_obj;
	double		t;

	cone_obj.type = CONE;
	cone_obj.shape.cone = cone;
	if (cone.closed == false || fabs(r.direction.y) < EPSILON)
		return (xs);
	t = (cone.minimum - r.origin.y) / r.direction.y;
	if (check_cap_cone(r, t, cone, cone.minimum))
	{
		xs.items[xs.count] = ff_intersection(t, cone_obj);
		xs.count++;
	}
	t = (cone.maximum - r.origin.y) / r.direction.y;
	if (check_cap_cone(r, t, cone, cone.maximum))
	{
		xs.items[xs.count] = ff_intersection(t, cone_obj);
		xs.count++;
	}
	return (xs);
}

t_tuple	cone_normal_at(t_cone cone, t_tuple point)
{
	t_tuple	normal;
	t_tuple	norm;
	double	y;

	(void)cone;
	y = sqrt(point.x * point.x + point.z * point.z);
	if (point.y > 0)
		y = -y;
	normal = vector(point.x, y, point.z);
	norm = (normal);
	return (norm);
}

t_object	cone_obj(t_cone cone)
{
	t_object	obj;

	obj.type = CONE;
	obj.shape.cone = cone;
	return (obj);
}
