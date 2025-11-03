/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   world_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: machaouk <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/29 16:24:52 by machaouk          #+#    #+#             */
/*   Updated: 2025/11/02 16:27:40 by machaouk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../header.h"

void	inter_world(t_intersections xs, t_intersection *min)
{
	int	j;

	j = 0;
	while (j < xs.count)
	{
		if (xs.items[j].valid && xs.items[j].t > 0
			&& xs.items[j].t < min->t)
		{
			*min = xs.items[j];
			min->valid = true;
		}
		j++;
	}
}

t_intersection	intersect_world(t_world w, t_ray r)
{
	t_intersection	min;
	t_intersections	xs;
	int				i;

	min.valid = false;
	min.t = INFINITY;
	if (!w.valid || !r.valid)
		return (min);
	i = 0;
	while (i < w.count)
	{
		xs = intersect(w.obj[i], r);
		if (!xs.valid)
		{
			i++;
			continue ;
		}
		inter_world(xs, &min);
		i++;
	}
	return (min);
}

void	past_comps(t_object obj, t_comps *c)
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
	past_comps(i.object, &c);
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

	uv = compute_uv(*c);
	if (c->bump_img.img)
		c->normalv = transform_normal(c, uv);
	if (c->img.img)
	{
		sampled = sample_normal_map(uv, c->img);
		sampled_unit = rgb_to_unit(sampled);
		c->material.color = sampled_unit;
	}
}
