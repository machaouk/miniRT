/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   transformation_util.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zelgharb <zelgharb@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/28 23:49:56 by zelgharb          #+#    #+#             */
/*   Updated: 2025/10/28 23:52:05 by zelgharb         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../header.h"

t_tuple	reflection(t_tuple p)
{
	return (mult_scaling(p, -1, 1, 1));
}

t_matrix	rotation_x(double r)
{
	t_matrix	m;

	m = create_matrix(4, 4);
	m.array[0][0] = 1;
	m.array[1][1] = cos(r);
	m.array[1][2] = -sin(r);
	m.array[2][1] = sin(r);
	m.array[2][2] = cos(r);
	m.array[3][3] = 1;
	return (m);
}

t_matrix	rotation_y(double r)
{
	t_matrix	m;

	m = create_matrix(4, 4);
	m.array[0][0] = cos(r);
	m.array[0][2] = sin(r);
	m.array[1][1] = 1;
	m.array[2][0] = -sin(r);
	m.array[2][2] = cos(r);
	m.array[3][3] = 1;
	return (m);
}

t_matrix	rotation_z(double r)
{
	t_matrix	m;

	m = create_matrix(4, 4);
	m.array[0][0] = cos(r);
	m.array[0][1] = -sin(r);
	m.array[1][0] = sin(r);
	m.array[1][1] = cos(r);
	m.array[2][2] = 1;
	m.array[3][3] = 1;
	return (m);
}

t_tuple	mult_rotation(t_tuple p, double r, char axis)
{
	t_matrix	m;
	t_tuple		result;

	m = create_matrix(4, 4);
	if (axis == 'x')
		m = rotation_x(r);
	else if (axis == 'y')
		m = rotation_y(r);
	else if (axis == 'z')
		m = rotation_z(r);
	result = multi_matrix_tuple(m, p);
	return (result);
}
