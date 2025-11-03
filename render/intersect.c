/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   intersect.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: machaouk <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/28 22:30:17 by zelgharb          #+#    #+#             */
/*   Updated: 2025/11/02 15:44:38 by machaouk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../header.h"

t_intersections	inter_cyo(t_object obj, t_ray r)
{
	t_intersections	xs;
	t_ray			local_ray;

	ft_memset(&xs, 0, sizeof(t_intersections));
	if (obj.type == CYLINDER)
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
	return (xs);
}

t_intersections	intersect(t_object obj, t_ray r)
{
	t_intersections	xs;
	t_ray			local_ray;

	ft_memset(&xs, 0, sizeof(t_intersections));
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
	else if (obj.type == CYLINDER || obj.type == CONE)
		return (inter_cyo(obj, r));
	else
	{
		xs.valid = false;
		xs.count = 0;
		return (xs);
	}
	return (xs);
}

t_intersections	sort_intersections(int count, t_intersections xs)
{
	int				j;
	int				i;
	t_intersection	tmp;

	i = 0;
	while ((i < (count - 1)))
	{
		j = 0;
		while (j < (count - i - 1))
		{
			if (xs.items[j].t > xs.items[j + 1].t)
			{
				tmp = xs.items[j];
				xs.items[j] = xs.items[j + 1];
				xs.items[j + 1] = tmp;
			}
			j++;
		}
		i++;
	}
	return (xs);
}

t_intersections	ff_intersections(int count, t_intersection *list)
{
	t_intersections	xs;
	int				i;

	if (count >= MAX_INTERSECTIONS)
	{
		printf("Error: ff_intersections count > MAX_INTERSECTIONS\n");
		xs.valid = false;
		xs.count = 0;
		return (xs);
	}
	xs.valid = true;
	xs.count = count;
	i = 0;
	while (i < count && (i < MAX_INTERSECTIONS))
	{
		xs.items[i] = list[i];
		i++;
	}
	return (sort_intersections(count, xs));
}

void	check_t_cyl(t_intersections *xs, t_ray r, double t, t_cylinder cyl)
{
	double	y;

	y = r.origin.y + t * r.direction.y;
	if (y > cyl.minimum && y < cyl.maximum)
	{
		xs->items[xs->count] = ff_intersection(t, cylinder_obj(cyl));
		xs->count++;
	}
}
