/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   planes.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: machaouk <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/29 12:37:17 by machaouk          #+#    #+#             */
/*   Updated: 2025/10/29 12:57:12 by machaouk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../header.h"

t_matrix	normal_at_sp(t_object obj, t_tuple world_point,
	t_tuple *local_normal)
{
	t_tuple		local_point;
	t_matrix	inv;
	t_matrix	transp;

	inv = inverse(obj.shape.sp.transform_s);
	local_point = multi_matrix_tuple(inv, world_point);
	*local_normal = subtract_tuples(local_point, point(0, 0, 0));
	transp = transposing_matrix(inv);
	return (transp);
}

t_matrix	normal_at_pl(t_object obj, t_tuple world_point,
	t_tuple *local_normal)
{
	t_tuple		local_point;
	t_matrix	inv;
	t_matrix	transp;

	inv = inverse(obj.shape.pl.transform_p);
	local_point = multi_matrix_tuple(inv, world_point);
	*local_normal = vector(0.0, 1.0, 0.0);
	transp = transposing_matrix(inv);
	return (transp);
}

t_matrix	normal_at_cy(t_object obj, t_tuple world_point,
	t_tuple *local_normal)
{
	t_tuple		local_point;
	t_matrix	inv;
	t_matrix	transp;

	inv = inverse(obj.shape.cyl.transform_c);
	local_point = multi_matrix_tuple(inv, world_point);
	*local_normal = local_normal_at(obj.shape.cyl, local_point);
	transp = transposing_matrix(inv);
	return (transp);
}

t_matrix	normal_at_co(t_object obj, t_tuple world_point,
	t_tuple *local_normal)
{
	t_tuple		local_point;
	t_matrix	inv;
	t_matrix	transp;

	inv = inverse(obj.shape.cone.transform_c);
	local_point = multi_matrix_tuple(inv, world_point);
	*local_normal = cone_normal_at(obj.shape.cone, local_point);
	transp = transposing_matrix(inv);
	return (transp);
}

t_tuple	normal_at(t_object obj, t_tuple world_point)
{
	t_tuple		local_normal;
	t_tuple		world_normal;
	t_matrix	transp;

	if (obj.type == SPHERE)
		transp = normal_at_sp(obj, world_point, &local_normal);
	else if (obj.type == PLANE)
		transp = normal_at_pl(obj, world_point, &local_normal);
	else if (obj.type == CYLINDER)
		transp = normal_at_cy(obj, world_point, &local_normal);
	else if (obj.type == CONE)
		transp = normal_at_co(obj, world_point, &local_normal);
	else
		return (vector(0, 0, 0));
	world_normal = multi_matrix_tuple(transp, local_normal);
	world_normal.w = 0.0;
	return (normalize(world_normal));
}
