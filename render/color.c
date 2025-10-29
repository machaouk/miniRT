/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   color.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zelgharb <zelgharb@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/28 21:49:58 by zelgharb          #+#    #+#             */
/*   Updated: 2025/10/29 00:10:24 by zelgharb         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../header.h"

t_color	testcolor(double red, double green, double blue)
{
	t_color	c;

	c.red = red;
	c.green = green;
	c.blue = blue;
	return (c);
}

t_color	addition_color(t_color firt_color, t_color sec_color)
{
	t_color	mix;

	mix.red = firt_color.red + sec_color.red;
	mix.green = firt_color.green + sec_color.green;
	mix.blue = firt_color.blue + sec_color.blue;
	return (mix);
}

t_color	substract_color(t_color firt_color, t_color sec_color)
{
	t_color	mix;

	mix.red = firt_color.red - sec_color.red;
	mix.green = firt_color.green - sec_color.green;
	mix.blue = firt_color.blue - sec_color.blue;
	return (mix);
}

t_color	multiply_color(t_color color, double coeff)
{
	t_color	mix;

	mix.red = color.red * coeff;
	mix.green = color.green * coeff;
	mix.blue = color.blue * coeff;
	return (mix);
}

t_color	multiply_two_color(t_color firt_color, t_color sec_color)
{
	t_color	mix;

	mix.red = firt_color.red * sec_color.red;
	mix.green = firt_color.green * sec_color.green;
	mix.blue = firt_color.blue * sec_color.blue;
	return (mix);
}
