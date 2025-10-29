/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   intersect.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zelgharb <zelgharb@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/28 22:30:17 by zelgharb          #+#    #+#             */
/*   Updated: 2025/10/29 00:51:03 by zelgharb         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../header.h"

t_intersections	intersect_world(t_world w, t_ray r)
{
	t_intersections	xs1;
	t_intersections	xs;
	t_intersection	x[MAX_INTERSECTIONS];
	int     i;
	int     j;
	int     total;

	xs.count = 0;
	xs.valid = false;
	if(!w.valid || !r.valid)
		return (xs);
	i = 0;
	total = 0;
	while(i < w.count && i < MAX_INTERSECTIONS)
	{
		xs1 = intersect(w.obj[i], r);
		j = 0;
		while(xs1.valid == true && j < xs1.count 
			&& j < MAX_INTERSECTIONS && total < MAX_INTERSECTIONS)
		{
			x[total] = xs1.items[j];
			j++;
			total++;
		}
		i++;
	}
	xs = ff_intersections(total, x);
	return (xs);
}

t_intersections intersect(t_object obj, t_ray r)
{
    t_ray           local_ray;
    t_intersections xs;

    xs.valid = false;
    xs.count = 0;

    if (obj.type == SPHERE)
    {
	local_ray = transform(r, inverse(obj.shape.sp.transform_s));
	xs = sp_intersect(obj.shape.sp, local_ray);
    }
    else if (obj.type == PLANE)
    {
	local_ray = transform(r, inverse(obj.shape.pl.transform_p));
	xs = pl_intersect(obj.shape.pl, local_ray);
    }
    else if (obj.type == CYLINDER)
    {
	local_ray = transform(r, inverse(obj.shape.cyl.transform_c));
	 xs = cyl_intersect(obj.shape.cyl, local_ray);
	if (xs.count > 0)
	    xs = ff_intersections(xs.count, xs.items);
    }
    else if (obj.type == CONE)
    {
	local_ray = transform(r, inverse(obj.shape.cone.transform_c));
	xs = cone_intersect(obj.shape.cone, local_ray);
	if (xs.count > 0)
	    xs = ff_intersections(xs.count, xs.items);
    }
    else
    {
	xs.valid = false;
	xs.count = 0;
	return (xs);
    }
    return (xs);
}

void	calculate_discriminant(t_intersections *xs, double a,
					double b, double c)
{
	double	discriminat;

	discriminat = pow(b, 2) - (4 * a * c);
	if (discriminat > 0)
	{
		xs->count = 2;
		(*xs).items[0].t = (-b - sqrt(discriminat)) / (2 * a);
		(*xs).items[1].t = (-b + sqrt(discriminat)) / (2 * a);
	}
	else if (scalars_equal(discriminat, 0.0))
	{
		xs->count = 2;
		(*xs).items[0].t = (-b - sqrt(discriminat)) / (2 * a);
		(*xs).items[1].t = (-b - sqrt(discriminat)) / (2 * a);
	}
	else
	{
		xs->count = 0;
		xs->items[0].valid = false;
		xs->items[1].valid = false;
		xs->valid = false;
	}
}
