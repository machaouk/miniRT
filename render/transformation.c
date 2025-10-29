/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   transformation.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zelgharb <zelgharb@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/28 23:47:57 by zelgharb          #+#    #+#             */
/*   Updated: 2025/10/28 23:50:14 by zelgharb         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../header.h"

t_matrix	translation(double x, double y, double z)
{
	t_matrix	matrix;

	matrix = create_matrix(4, 4);
	matrix.array[0][0] = 1.0;
	matrix.array[0][3] = x;
	matrix.array[1][1] = 1.0;
	matrix.array[1][3] = y;
	matrix.array[2][2] = 1.0;
	matrix.array[2][3] = z;
	matrix.array[3][3] = 1.0;
	return (matrix);
}

t_tuple	mult_trans(t_tuple p, double x, double y, double z)
{
	t_matrix	m;
	t_tuple		result;

	m = translation(x, y, z);
	result = multi_matrix_tuple(m, p);
	return (result);
}

t_tuple	mult_inverse_trans(t_tuple p, double x, double y, double z)
{
	t_matrix	m;
	t_matrix	m_inverse;
	t_tuple		result;

	m = translation(x, y, z);
	m_inverse = inverse(m);
	result = multi_matrix_tuple(m_inverse, p);
	return (result);
}

t_matrix	scaling(double x, double y, double z)
{
	t_matrix	m;

	m = create_matrix(4, 4);
	m.array[0][0] = x;
	m.array[1][1] = y;
	m.array[2][2] = z;
	m.array[3][3] = 1.0;
	return (m);
}

t_tuple	mult_scaling(t_tuple p, double x, double y, double z)
{
	t_matrix	m;
	t_tuple		result;

	m = scaling(x, y, z);
	result = multi_matrix_tuple(m, p);
	return (result);
}
