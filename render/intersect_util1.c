/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   intersect_util1.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zelgharb <zelgharb@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/29 00:47:59 by zelgharb          #+#    #+#             */
/*   Updated: 2025/10/29 20:05:08 by zelgharb         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../header.h"

void	check_t_cone(t_intersections *xs, t_ray r, double t, t_cone cone)
{
	double	y;

	y = r.origin.y + t * r.direction.y;
	if (y > cone.minimum && y < cone.maximum)
	{
		xs->items[xs->count] = ff_intersection(t, cone_obj(cone));
		xs->count++;
	}
}

t_intersections	handle_invalid_ray(t_cylinder cyl, t_ray r)
{
	t_intersections	xs;

	init_xs_cyl(&xs, cyl);
	xs.valid = false;
	xs.items[0].valid = false;
	xs.items[1].valid = false;
	if (!r.valid)
		return (xs);
	return (xs);
}

t_intersections	cyl_intersect(t_cylinder cyl, t_ray r)
{
	t_intersections	xs;
	double			tab[4];

	xs = handle_invalid_ray(cyl, r);
	if (!r.valid)
		return (xs);
	tab[0] = pow(r.direction.x, 2) + pow(r.direction.z, 2);
	if (fabs(tab[0]) < EPSILON)
		return (intersect_caps(cyl, r, xs));
	tab[1] = 2 * r.origin.x * r.direction.x + 2 * r.origin.z * r.direction.z;
	tab[2] = pow(r.origin.x, 2) + pow(r.origin.z, 2) - 1;
	tab[3] = pow(tab[1], 2) - (4 * tab[0] * tab[2]);
	if (tab[3] < 0)
		return (intersect_caps(cyl, r, xs));
	check_t_cyl(&xs, r, (-tab[1] - sqrt(tab[3])) / (2 * tab[0]), cyl);
	check_t_cyl(&xs, r, (-tab[1] + sqrt(tab[3])) / (2 * tab[0]), cyl);
	xs = intersect_caps(cyl, r, xs);
	return (xs);
}

t_intersections	handle_invalid_cone_ray(t_cone cone, t_ray r)
{
	t_intersections	xs;

	init_xs_cone(&xs, cone);
	xs.valid = false;
	xs.items[0].valid = false;
	xs.items[1].valid = false;
	if (!r.valid)
		return (xs);
	return (xs);
}

t_intersections	cone_intersect(t_cone cone, t_ray r)
{
	t_intersections	xs;
	double			tab[4];

	xs = handle_invalid_cone_ray(cone, r);
	if (!r.valid)
		return (xs);
	tab[0] = pow(r.direction.x, 2) - pow(r.direction.y, 2)
		+ pow(r.direction.z, 2);
	if (fabs(tab[0]) < EPSILON)
		return (intersect_caps_cone(cone, r, xs));
	tab[1] = 2 * r.origin.x * r.direction.x - 2 * r.origin.y * r.direction.y
		+ 2 * r.origin.z * r.direction.z;
	tab[2] = pow(r.origin.x, 2) - pow(r.origin.y, 2) + pow(r.origin.z, 2);
	tab[3] = pow(tab[1], 2) - (4 * tab[0] * tab[2]);
	if (tab[3] < 0)
		return (intersect_caps_cone(cone, r, xs));
	check_t_cone(&xs, r, (-tab[1] - sqrt(tab[3])) / (2 * tab[0]), cone);
	check_t_cone(&xs, r, (-tab[1] + sqrt(tab[3])) / (2 * tab[0]), cone);
	return (intersect_caps_cone(cone, r, xs));
}
