/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   light.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: machaouk <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/28 23:11:38 by zelgharb          #+#    #+#             */
/*   Updated: 2025/10/30 21:14:38 by machaouk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../header.h"

static t_color	calc_diffuse(t_material m, t_color eff_color,
		t_tuple lightv, t_tuple normalv)
{
	double	light_dot_normal;

	light_dot_normal = dot_product(lightv, normalv);
	if (light_dot_normal < 0)
		return (testcolor(0, 0, 0));
	return (multiply_color(eff_color, m.diffuse * light_dot_normal));
}

static t_color	calc_specular(t_comps c, t_light light, t_tuple lightv)
{
	t_tuple	neg_lightv;
	t_tuple	reflectv;
	double	reflect_dot_eye;
	double	factor;
	double	specular;

	neg_lightv = negate(lightv);
	reflectv = reflect(neg_lightv, c.normalv);
	reflect_dot_eye = dot_product(reflectv, c.eyev);
	if (reflect_dot_eye <= 0)
		return (testcolor(0, 0, 0));
	factor = pow(reflect_dot_eye, c.material.shininess);
	if (c.bump_img.img || c.img.img)
		specular = 0.0;
	else
		specular = c.material.specular;
	return (multiply_color(light.intensity, specular * factor));
}

t_color	lighting(t_world w, t_light light, t_comps c, bool in_shadow)
{
	t_color	tab[5];
	t_tuple	lightv;

	if (c.material.pattern.valid)
		tab[0] = pattern_at_shape(c.material.pattern, c.obj, c.over_point);
	else
		tab[0] = c.material.color;
	tab[1] = multiply_two_color(tab[0], light.intensity);
	tab[2] = multiply_two_color(tab[0], w.ambient);
	if (in_shadow)
		return (tab[2]);
	lightv = normalize(subtract_tuples(light.position, c.over_point));
	tab[3] = calc_diffuse(c.material, tab[1], lightv, c.normalv);
	tab[4] = calc_specular(c, light, lightv);
	return (addition_color(addition_color(tab[2], tab[3]), tab[4]));
}
