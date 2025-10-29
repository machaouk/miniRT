/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bump_map.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: machaouk <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/29 12:44:31 by machaouk          #+#    #+#             */
/*   Updated: 2025/10/29 12:51:55 by machaouk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../header.h"

t_uv	compute_uv(t_comps c)
{
	t_uv	uv;

	uv.u = 0.0;
	uv.v = 0.0;
	if (c.obj.type == SPHERE)
		uv = spherical_map(c);
	else if (c.obj.type == CYLINDER)
		uv = cylindrical_map(c);
	else if (c.obj.type == PLANE)
		uv = planar_map(c);
	return (uv);
}

t_tuple	tangent_to_world(t_tuple t, t_tuple b, t_color color, t_tuple n)
{
	t_tuple	world_normal;
	t_tuple	wx;
	t_tuple	wy;
	t_tuple	wz;
	t_tuple	map_normal;

	map_normal = rgb_to_normal(color);
	wx = multiply_scalar(t, map_normal.x);
	wy = multiply_scalar(b, map_normal.y);
	wz = multiply_scalar(n, map_normal.z);
	world_normal = adding_tuples(adding_tuples(wx, wy), wz);
	world_normal = normalize(world_normal);
	return (world_normal);
}

void	compute_tangentspace(t_comps c, t_uv uv, t_tuple *t, t_tuple *b)
{
	double	phi;
	t_tuple	axis;
	t_tuple	reference;

	if (c.obj.type == SPHERE)
	{
		phi = 2 * M_PI * uv.u;
		*t = normalize(vector(-sin(phi), 0, cos(phi)));
		*b = normalize(cross(c.normalv, *t));
	}
	else if (c.obj.type == CYLINDER)
	{
		axis = normalize(c.obj.shape.cyl.direction);
		*t = normalize(cross(axis, c.normalv));
		*b = axis;
	}
	else if (c.obj.type == PLANE)
	{
		reference = vector(0, 1, 0);
		if (fabs(dot_product(c.normalv, reference)) > 0.999)
			reference = vector(0, 0, 1);
		*t = normalize(cross(reference, c.normalv));
		*b = normalize(cross(c.normalv, *t));
	}
}

t_color	sample_normal_map(t_uv uv, t_texture img)
{
	t_color	color;
	int		pixel;
	int		x;
	int		y;

	uv.u = uv.u - floor(uv.u);
	uv.v = uv.v - floor(uv.v);
	x = (int)(uv.u * (img.width - 1));
	y = (int)((1 - uv.v) * (img.height - 1));
	if (x < 0)
		x = 0;
	if (y < 0)
		y = 0;
	if (x >= img.width)
		x = img.width - 1;
	if (y >= img.height)
		y = img.height - 1;
	pixel = *(int *)(img.addr + (y * img.line_len + x * (img.bpp / 8)));
	color.red = (pixel >> 16) & 0xFF;
	color.green = (pixel >> 8) & 0xFF;
	color.blue = pixel & 0xFF;
	return (color);
}

t_tuple	transform_normal(t_comps *c)
{
	t_color		color;
	t_uv		uv;
	t_tuple		t;
	t_tuple		b;
	t_matrix	transf;

	uv = compute_uv(*c);
	compute_tangentspace(*c, uv, &t, &b);
	transf = create_matrix(4, 4);
	if (c->obj.type == SPHERE)
		transf = c->obj.shape.sp.transform_s;
	else if (c->obj.type == PLANE)
		transf = c->obj.shape.pl.transform_p;
	else if (c->obj.type == CYLINDER)
		transf = c->obj.shape.cyl.transform_c;
	t = multi_matrix_tuple(transf, vector(t.x, t.y, t.z));
	b = multi_matrix_tuple(transf, vector(b.x, b.y, b.z));
	t = normalize(t);
	b = normalize(b);
	color = sample_normal_map(uv, c->bump_img);
	return (tangent_to_world(t, b, color, c->normalv));
}
