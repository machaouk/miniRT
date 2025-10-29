/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   color_util.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zelgharb <zelgharb@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/29 00:10:54 by zelgharb          #+#    #+#             */
/*   Updated: 2025/10/29 00:10:55 by zelgharb         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../header.h"

int	convert_color(t_color c)
{
	int	r;
	int	g;
	int	b;

	r = (int)(fmin(fmax(c.red, 0.0), 1.0) * 255);
	g = (int)(fmin(fmax(c.green, 0.0), 1.0) * 255);
	b = (int)(fmin(fmax(c.blue, 0.0), 1.0) * 255);
	return ((r << 16) | (g << 8) | b);
}

void	write_pixel(t_mlx mlx, int x, int y, int color)
{
	char	*dst;

	dst = mlx.addr + (y * (mlx.line_len) + x * ((mlx.bpp) / 8));
	*(unsigned int *)dst = color;
}
