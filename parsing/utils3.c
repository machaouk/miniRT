/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils3.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: machaouk <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/30 01:05:32 by machaouk          #+#    #+#             */
/*   Updated: 2025/10/30 01:07:44 by machaouk         ###   ########.fr       */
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
