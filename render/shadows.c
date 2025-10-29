/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   shadows.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zelgharb <zelgharb@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/28 23:31:32 by zelgharb          #+#    #+#             */
/*   Updated: 2025/10/28 23:31:32 by zelgharb         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../header.h"

bool	is_shadowed(t_world world, t_tuple point, t_light light)
{
	t_tuple				v;
	double				distance_to_light;
	t_ray				shadow_ray;
	t_intersection		h;

	v = subtract_tuples(light.position, point);
	distance_to_light = magnitude(v);
	shadow_ray = creat_ray(point, normalize(v));
	h = hit(intersect_world(world, shadow_ray));
	if (h.valid && h.t < distance_to_light)
		return (true);
	return (false);
}
