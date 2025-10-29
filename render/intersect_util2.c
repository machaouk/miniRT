/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   intersect_util2.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: machaouk <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/29 00:49:32 by zelgharb          #+#    #+#             */
/*   Updated: 2025/10/29 11:51:33 by machaouk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../header.h"

void	init_xs(t_intersections *xs, t_sphere s)
{
	xs->count = 0;
	xs->items[0].t = 0;
	xs->items[1].t = 0;
	xs->items[0].object.type = SPHERE;
	xs->items[1].object.type = SPHERE;
	xs->items[0].object.shape.sp = s;
	xs->items[1].object.shape.sp = s;
	xs->items[0].valid = true;
	xs->items[1].valid = true;
	xs->valid = true;
}

t_intersections	sp_intersect(t_sphere s, t_ray r)
{
	t_intersections	xs;
	t_tuple	sphere_to_ray;
	double	a, b, c;

	init_xs(&xs, s);
	if(!r.valid)
	{
		xs.valid = false;
		xs.items[0].valid = false;
		xs.items[1].valid = false;
		return (xs);
	}
	sphere_to_ray = subtract_tuples(r.origin, point(0,0,0));
	a = dot_product(r.direction, r.direction);
	b = 2 *(dot_product(r.direction, sphere_to_ray));
	c = dot_product(sphere_to_ray, sphere_to_ray) - 1;
	calculate_discriminant(&xs, a, b, c);
	return (xs);
}

t_intersections	pl_intersect(t_plane pl, t_ray r)
{
	t_intersections	xs;
	double			t;

	xs.count = 0;
	xs.valid = false;
	if (fabs(r.direction.y) < EPSILON)
		return (xs);
	t = -(r.origin.y) / r.direction.y;
	if (t < EPSILON)
		return (xs);
	// xs.items[0] = ff_intersection(t, plane_obj(pl));
	xs.items[0].object.type = PLANE;
	xs.items[0].object.shape.pl = pl;
	xs.items[0].object.valid = true;
	xs.items[0].t = t;
	xs.items[0].valid = true;
	xs.count = 1;
	xs.valid = true;
	return (xs);
}

void	init_xs_cyl(t_intersections *xs, t_cylinder cyl)
{
	xs->count = 0;
	xs->items[0].t = 0;
	xs->items[1].t = 0;
	xs->items[0].object.type = CYLINDER;
	xs->items[1].object.type = CYLINDER;
	xs->items[0].object.shape.cyl = cyl;
	xs->items[1].object.shape.cyl = cyl;
	xs->items[0].valid = true;
	xs->items[1].valid = true;
	xs->valid = true;
}
