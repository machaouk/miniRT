/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: machaouk <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/29 12:47:45 by machaouk          #+#    #+#             */
/*   Updated: 2025/10/30 13:02:04 by machaouk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../header.h"

t_color	reflected_color(t_data *d, t_comps c, int remaining)
{
	t_color	col;
	t_color	col_at;
	t_ray	reflect_ray;

	col = testcolor(0, 0, 0);
	if (remaining <= 0)
		return (col);
	if (scalars_equal((c.material.reflective), 0.0))
		return (col);
	reflect_ray = creat_ray(c.over_point, c.reflectv);
	col_at = color_at(d, reflect_ray, (remaining - 1));
	col = multiply_color(col_at, c.material.reflective);
	return (col);
}

void	compute_col(t_comps c, t_tuple *t, t_tuple *b)
{
	t_tuple	axis;

	if (c.obj.type == CYLINDER)
	{
		axis = normalize(c.obj.shape.cyl.direction);
		*t = normalize(cross(axis, c.normalv));
		*b = axis;
	}
	else if (c.obj.type == CONE)
	{
		axis = normalize(c.obj.shape.cone.direction);
		*t = normalize(cross(axis, c.normalv));
		*b = axis;
	}
}

t_color	rgb_to_unit(t_color c)
{
	t_color	out;

	out.red = c.red / 255.0;
	out.green = c.green / 255.0;
	out.blue = c.blue / 255.0;
	return (out);
}
