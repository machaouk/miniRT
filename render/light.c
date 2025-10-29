/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   light.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zelgharb <zelgharb@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/28 23:11:38 by zelgharb          #+#    #+#             */
/*   Updated: 2025/10/28 23:11:51 by zelgharb         ###   ########.fr       */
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
		specular = 0.1;
	else
		specular = c.material.specular;
	return (multiply_color(light.intensity, specular * factor));
}

t_color	lighting(t_world w, t_light light, t_comps c, bool in_shadow)
{
	t_color	basic_color;
	t_color	eff_color;
	t_color	ambient;
	t_color	diffuse;
	t_color	specular;
	t_tuple	lightv;

	if (c.material.pattern.valid)
		basic_color = pattern_at_shape(c.material.pattern, c.obj, c.over_point);
	else
		basic_color = c.material.color;
	eff_color = multiply_two_color(basic_color, light.intensity);
	ambient = multiply_two_color(basic_color, w.ambient);
	if (in_shadow)
		return (ambient);
	lightv = normalize(subtract_tuples(light.position, c.over_point));
	diffuse = calc_diffuse(c.material, eff_color, lightv, c.normalv);
	specular = calc_specular(c, light, lightv);
	return (addition_color(addition_color(ambient, diffuse), specular));
}
