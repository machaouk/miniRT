/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   patterns.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zelgharb <zelgharb@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/28 23:20:16 by zelgharb          #+#    #+#             */
/*   Updated: 2025/10/28 23:20:33 by zelgharb         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../header.h"

t_color	get_pattern_color(t_pattern pattern, t_tuple p, t_tuple world_point)
{
	if (pattern.type == STRIPE)
		return (stripe_at(pattern, p));
	else if (pattern.type == GRADIENT)
		return (gradient_pattern(pattern, p));
	else if (pattern.type == RING)
		return (ring_pattern(pattern, p));
	else if (pattern.type == CHECKER)
	{
		if (((int)floor(world_point.x) + (int)floor(world_point.y)
				+ (int)floor(world_point.z)) % 2 == 0)
			return (pattern.a);
		return (pattern.b);
	}
	return (testcolor(0, 0, 0));
}

t_color	pattern_at_shape(t_pattern pattern, t_object object,
	t_tuple world_point)
{
	t_tuple		object_point;
	t_tuple		pattern_point;
	t_matrix	obj_transform;

	obj_transform = get_object_transform(object);
	object_point = multi_matrix_tuple(obj_transform, world_point);
	pattern_point = multi_matrix_tuple(pattern.transform_pat, object_point);
	return (get_pattern_color(pattern, pattern_point, world_point));
}
