/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   patterns_util.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zelgharb <zelgharb@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/28 23:20:22 by zelgharb          #+#    #+#             */
/*   Updated: 2025/10/28 23:20:22 by zelgharb         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../header.h"

t_pattern	stripe_pattern(t_color a, t_color b)
{
	t_pattern	pattern;

	pattern.a = a;
	pattern.b = b;
	pattern.valid = 1;
	pattern.transform_pat = identity_matrix();
	return (pattern);
}

t_color	stripe_at(t_pattern pattern, t_tuple point)
{
	if (!pattern.valid)
		return (testcolor(0, 0, 0));
	if (((int)round(point.x)) % 2 == 0)
		return (pattern.a);
	else
		return (pattern.b);
}

t_color	gradient_pattern(t_pattern gradient, t_tuple point)
{
	t_color	distance;
	double	fraction;

	distance = substract_color(gradient.b, gradient.a);
	fraction = point.x - floor(point.x);
	return (addition_color(gradient.a, multiply_color(distance, fraction)));
}

t_color	ring_pattern(t_pattern pattern, t_tuple point)
{
	if ((int)floor(sqrt(pow(point.x, 2) + pow(point.z, 2))) % 2 == 0)
		return (pattern.a);
	return (pattern.b);
}

t_matrix	get_object_transform(t_object object)
{
	if (object.type == SPHERE)
		return (object.shape.sp.transform_s);
	else if (object.type == PLANE)
		return (object.shape.pl.transform_p);
	else if (object.type == CYLINDER)
		return (object.shape.cyl.transform_c);
	else if (object.type == CONE)
		return (object.shape.cone.transform_c);
	return (identity_matrix());
}
