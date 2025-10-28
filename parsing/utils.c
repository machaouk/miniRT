/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: machaouk <marvin@42.fr>                    #+#  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025-10-28 17:53:34 by machaouk          #+#    #+#             */
/*   Updated: 2025-10-28 17:53:34 by machaouk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../header.h"

bool	ft_msg(char *msg, char c)
{
	write(2, "Error\nminiRT: ", 14);
	write(2, msg, ft_strlen(msg));
	write(2, &c, 1);
	write(2, "'\n", 2);
	return (false);
}

bool	parse_material(char **arr, void *obj, t_type type)
{
	t_material	*m;
	bool		flag;

	flag = true;
	if (type == SPHERE)
		m = &((t_sphere *)obj)->material;
	else if (type == PLANE)
		m = &((t_plane *)obj)->material;
	else if (type == CYLINDER)
		m = &((t_cylinder *)obj)->material;
	else if (type == CONE)
		m = &((t_cone *)obj)->material;
	if (ft_strcmp("ref", arr[0]) == 0)
	{
		m->reflective = ft_atof(arr[1], &flag);
		if (!flag || m->reflective < 0.0 || m->reflective > 100.0)
			return (print_error("Too big reflection\n"), false);
	}
	else
		return (print_error("Unknown identifier\n"), false);
	return (true);
}

void	fill_args(t_texture **b, t_texture **i, void *obj, t_type type)
{
	if (type == SPHERE)
	{
		*b = &((t_sphere *)obj)->bump_img;
		*i = &((t_sphere *)obj)->img;
	}
	else if (type == PLANE)
	{
		*b = &((t_plane *)obj)->bump_img;
		*i = &((t_plane *)obj)->img;
	}
	else if (type == CYLINDER)
	{
		*b = &((t_cylinder *)obj)->bump_img;
		*i = &((t_cylinder *)obj)->img;
	}
	else if (type == CONE)
	{
		*b = &((t_cone *)obj)->bump_img;
		*i = &((t_cone *)obj)->img;
	}
}

bool	parse_extra_args(t_data *d, char *str, void *obj, t_type type)
{
	t_texture	*bump;
	t_texture	*img;
	char		**arr;
	int			lenght;

	lenght = 0;
	arr = ft_split(str, ':', &lenght);
	ft_malloc(0, 1, arr, free_arr);
	if (lenght != 2)
		return (print_error("Unknown identifier\n"), false);
	fill_args(&bump, &img, obj, type);
	if (ft_strcmp("bump", arr[0]) == 0)
	{
		if (!load_images(d, bump, arr[1]))
			return (false);
	}
	else if (ft_strcmp("texture", arr[0]) == 0)
	{
		if (!load_images(d, img, arr[1]))
			return (false);
	}
	else
		return (parse_material(arr, obj, type));
	return (true);
}

void	add_world(t_data *d, void *obj, t_type type)
{
	d->world.obj[d->world.count].type = type;
	if (type == SPHERE)
		d->world.obj[d->world.count].shape.sp = *((t_sphere *)obj);
	else if (type == PLANE)
		d->world.obj[d->world.count].shape.pl = *((t_plane *)obj);
	else if (type == CYLINDER)
		d->world.obj[d->world.count].shape.cyl = *((t_cylinder *)obj);
	else if (type == CONE)
		d->world.obj[d->world.count].shape.cone = *((t_cone *)obj);
	d->world.obj[d->world.count].valid = true;
	d->world.count++;
}
