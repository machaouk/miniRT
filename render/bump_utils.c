/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bump_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: machaouk <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/29 12:44:24 by machaouk          #+#    #+#             */
/*   Updated: 2025/10/30 12:58:15 by machaouk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../header.h"

t_uv	spherical_map(t_comps c)
{
	t_uv	uv;
	t_tuple	p_obj;
	double	theta;
	double	phi;
	double	raw_u;

	p_obj = multi_matrix_tuple(inverse(c.obj.shape.sp.transform_s), c.p);
	theta = atan2(p_obj.z, p_obj.x);
	phi = acos(p_obj.y);
	raw_u = theta / (2 * M_PI);
	uv.u = 1 - (raw_u + 0.5);
	uv.v = 1 - phi / M_PI;
	uv.u = uv.u - floor(uv.u);
	uv.v = uv.v - floor(uv.v);
	return (uv);
}

t_uv	planar_map(t_comps c)
{
	t_uv	uv;
	t_tuple	p_obj;

	p_obj = multi_matrix_tuple(inverse(c.obj.shape.pl.transform_p), c.p);
	uv.u = fmod(p_obj.x, 1);
	uv.v = fmod(p_obj.z, 1);
	return (uv);
}

t_uv	cylindrical_map(t_comps c)
{
	t_uv	uv;
	double	theta;
	double	raw_u;
	t_tuple	p_obj;

	p_obj = multi_matrix_tuple(inverse(c.obj.shape.cyl.transform_c), c.p);
	theta = atan2(p_obj.x, p_obj.z);
	raw_u = theta / (2 * M_PI);
	uv.u = 1 - (raw_u + 0.5);
	uv.v = fmod(p_obj.y, 1);
	return (uv);
}

t_uv	cone_map(t_comps c)
{
	t_uv	uv;
	double	theta;
	double	raw_u;
	t_tuple	p_obj;

	p_obj = multi_matrix_tuple(inverse(c.obj.shape.cone.transform_c), c.p);
	theta = atan2(p_obj.x, p_obj.z);
	raw_u = theta / (2 * M_PI);
	uv.u = 1 - (raw_u + 0.5);
	uv.v = fmod(p_obj.y, 1);
	return (uv);
}

t_tuple	rgb_to_normal(t_color c)
{
	t_tuple	n;

	n.x = (c.red / 255.0) * 2 - 1;
	n.y = (c.green / 255.0) * 2 - 1;
	n.z = (c.blue / 255.0) * 2 - 1;
	n = normalize(n);
	return (n);
}
