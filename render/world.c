/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   world.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: machaouk <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/29 16:13:52 by machaouk          #+#    #+#             */
/*   Updated: 2025/10/29 16:33:38 by machaouk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../header.h"

t_color	shade_hit(t_data *d, t_comps c, int remaining)
{
	t_color	color;
	t_color	surface;
	t_color	reflected;
	bool	shadowed;
	int		x;

	x = 0;
	bump_map(&c);
	color = testcolor(0, 0, 0);
	while (x < d->world.light_count && x < MAX_LIGHTS)
	{
		shadowed = is_shadowed(d->world, c.over_point, d->world.light[x]);
		surface = lighting(d->world, d->world.light[x], c, shadowed);
		color = addition_color(color, surface);
		x++;
	}
	reflected = reflected_color(d, c, remaining);
	color = addition_color(color, reflected);
	return (color);
}

t_color	color_at(t_data *d, t_ray r, int remaining)
{
	t_color			col;
	t_intersections	xs;
	t_intersection	i;
	t_comps			c;

	col = testcolor(0, 0, 0);
	xs = intersect_world(d->world, r);
	i = hit(xs);
	if (!i.valid)
		return (col);
	c = prepare_computations(i, r);
	col = shade_hit(d, c, remaining);
	return (col);
}

t_camera	camera(double field_of_view)
{
	t_camera	c;
	double		half_view;
	double		aspect;

	ft_memset(&c, 0, sizeof(t_camera));
	c.field_of_view = field_of_view * M_PI / 180.0;
	if (c.field_of_view < 0.1)
		printf("Warning: FOV is very small;"
			" the camera may appear ultra-zoomed.\n");
	c.transform_c = identity_matrix();
	half_view = tan(c.field_of_view / 2.0);
	aspect = HSIZE / VSIZE;
	if (aspect >= 1.0)
	{
		c.half_width = half_view;
		c.half_height = half_view / aspect;
	}
	else
	{
		c.half_width = half_view * aspect;
		c.half_height = half_view;
	}
	c.pixel_size = (c.half_width * 2.0) / HSIZE;
	return (c);
}

t_ray	ray_for_pixel(t_camera c, double x, double y)
{
	t_matrix	inv;
	t_tuple		origin;
	double		world_x;
	double		world_y;
	t_tuple		pixel;

	world_x = c.half_width - ((x + 0.5) * c.pixel_size);
	world_y = c.half_height - ((y + 0.5) * c.pixel_size);
	inv = inverse(c.transform_c);
	pixel = multi_matrix_tuple(inv, point(world_x, world_y, -1));
	origin = multi_matrix_tuple(inv, point(0, 0, 0));
	return (creat_ray(origin, subtract_tuples(pixel, origin)));
}

void	render(t_data *data)
{
	t_ray	r;
	t_color	clr;
	int		y;
	int		x;

	y = 0;
	while (y < VSIZE)
	{
		x = 0;
		while (x < HSIZE)
		{
			r = ray_for_pixel(data->world.camera, (double)x, (double)y);
			clr = color_at(data, r, 4);
			write_pixel(data->mlxb, x, y, convert_color(clr));
			x++;
		}
		y++;
	}
}
