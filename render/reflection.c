/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   reflection.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: machaouk <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/29 12:47:45 by machaouk          #+#    #+#             */
/*   Updated: 2025/10/29 12:49:03 by machaouk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../header.h"


t_color	reflected_color(t_data *d, t_comps c, int remaining)
{
	t_color	col;
	t_color	col_at;
	t_ray  	reflect_ray;

	col = testcolor(0, 0, 0);
	if(remaining <= 0)
		return (col);
	if(scalars_equal((c.material.reflective), 0.0))
		return (col);
	reflect_ray = creat_ray(c.over_point, c.reflectv);
	col_at = color_at(d, reflect_ray, (remaining - 1));
	col = multiply_color(col_at, c.material.reflective);
	return (col);
}
