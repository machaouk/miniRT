/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   matrix_util.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zelgharb <zelgharb@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/29 00:32:33 by zelgharb          #+#    #+#             */
/*   Updated: 2025/10/29 00:32:39 by zelgharb         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../header.h"

double	cofactor(t_matrix m, int row, int column)
{
	double	res;
	double	cof;

	res = minor_matrix(m, row, column);
	if ((row + column) % 2 == 0)
		cof = res;
	else
		cof = -res;
	return (cof);
}

double	det_big_matrix(t_matrix m)
{
	int			i;
	double		det;

	if (!m.valid || m.rows != m.colums)
		return (0.0);
	if (m.rows == 2 && m.colums == 2)
		return (determinat_2x2(m));
	i = 0;
	det = 0;
	while (i < m.colums)
	{
		det += (m.array[0][i] * cofactor(m, 0, i));
		i++;
	}
	return (det);
}

t_matrix	init_inverse_matrix(t_matrix a, double *det)
{
	t_matrix	b;

	b.valid = true;
	*det = det_big_matrix(a);
	b = create_matrix(a.rows, a.colums);
	if (scalars_equal(*det, 0.0))
	{
		b.valid = false;
		return (b);
	}
	return (b);
}

t_matrix	inverse(t_matrix a)
{
	t_matrix	b;
	double		c;
	double		det;
	int			i;
	int			j;

	b = init_inverse_matrix(a, &det);
	if (!b.valid)
		return (b);
	i = 0;
	while (i < a.rows)
	{
		j = 0;
		while (j < a.colums)
		{
			c = cofactor(a, i, j);
			b.array[j][i] = (c / det);
			j++;
		}
		i++;
	}
	return (b);
}

t_matrix	identity_matrix(void)
{
	t_matrix	m;

	m = create_matrix(4, 4);
	m.array[0][0] = 1.0;
	m.array[1][1] = 1.0;
	m.array[2][2] = 1.0;
	m.array[3][3] = 1.0;
	return (m);
}
