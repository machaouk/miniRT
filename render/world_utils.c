/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   world_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: machaouk <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/29 16:24:52 by machaouk          #+#    #+#             */
/*   Updated: 2025/10/29 17:57:23 by machaouk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../header.h"

void	inter_world(t_intersection *x, t_object obj, t_ray r, int *total)
{
	t_intersections		xs1;
	int					j;

	xs1 = intersect(obj, r);
	j = 0;
	while (xs1.valid == true && j < xs1.count
		&& j < MAX_INTERSECTIONS && *total < MAX_INTERSECTIONS)
	{
		x[*total] = xs1.items[j];
		j++;
		(*total)++;
	}
}

t_intersections	intersect_world(t_world w, t_ray r)
{
	t_intersections		xs;
	t_intersection		x[MAX_INTERSECTIONS];
	int					i;
	int					total;

	ft_memset(&xs, 0, sizeof(t_intersections));
	xs.valid = false;
	if (!w.valid || !r.valid)
		return (xs);
	i = 0;
	total = 0;
	while (i < w.count && i < MAX_INTERSECTIONS)
	{
		inter_world(x, w.obj[i], r, &total);
		i++;
	}
	xs = ff_intersections(total, x);
	return (xs);
}

void	past_somps(t_object obj, t_comps *c)
{
	if (obj.type == SPHERE)
	{
		c->material = obj.shape.sp.material;
		c->bump_img = obj.shape.sp.bump_img;
		c->img = obj.shape.sp.img;
	}
	else if (obj.type == PLANE)
	{
		c->material = obj.shape.pl.material;
		c->bump_img = obj.shape.pl.bump_img;
		c->img = obj.shape.pl.img;
	}
	else if (obj.type == CYLINDER)
	{
		c->material = obj.shape.cyl.material;
		c->bump_img = obj.shape.cyl.bump_img;
		c->img = obj.shape.cyl.img;
	}
	else if (obj.type == CONE)
	{
		c->material = obj.shape.cone.material;
		c->bump_img = obj.shape.cone.bump_img;
		c->img = obj.shape.cone.img;
	}
}

t_comps	prepare_computations(t_intersection i, t_ray r)
{
	t_comps	c;

	c.t = i.t;
	c.obj = i.object;
	past_somps(i.object, &c);
	c.p = position(r, c.t);
	c.eyev = negate(r.direction);
	c.normalv = normal_at(c.obj, c.p);
	if (dot_product(c.normalv, c.eyev) < 0.0)
	{
		c.inside = true;
		c.normalv = negate(c.normalv);
	}
	else
		c.inside = false;
	c.over_point = adding_tuples(c.p, multiply_scalar(c.normalv, EPSILON));
	c.reflectv = reflect(r.direction, c.normalv);
	return (c);
}

void	bump_map(t_comps *c)
{
	t_uv	uv;
	t_color	sampled;
	t_color	sampled_unit;

	if (c->bump_img.img)
		c->normalv = transform_normal(c);
	if (c->img.img)
	{
		uv = compute_uv(*c);
		sampled = sample_normal_map(uv, c->img);
		sampled_unit = rgb_to_unit(sampled);
		c->material.color = sampled_unit;
	}
}
