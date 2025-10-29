/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   matrix_util2.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zelgharb <zelgharb@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/29 00:33:31 by zelgharb          #+#    #+#             */
/*   Updated: 2025/10/29 00:33:37 by zelgharb         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../header.h"

t_matrix	transposing_matrix(t_matrix m)
{
	t_matrix	trans;
	int			i;
	int			j;

	j = 0;
	trans = create_matrix(m.colums, m.rows);
	while (j < m.colums)
	{
		i = 0;
		while (i < m.rows)
		{
			trans.array[j][i] = m.array[i][j];
			i++;
		}
		j++;
	}
	return (trans);
}

double	determinat_2x2(t_matrix m)
{
	double	det;

	det = (m.array[0][0] * m.array[1][1] - m.array[0][1] * m.array[1][0]);
	return (det);
}

t_matrix	init_submatrix(t_matrix a)
{
	t_matrix	s;

	if (a.rows > 4 || a.colums > 4 || a.rows < 2 || a.colums < 2)
	{
		s = create_matrix(1, 1);
		s.valid = false;
		return (s);
	}
	s = create_matrix(a.rows - 1, a.colums - 1);
	if (!s.valid)
		return (s);
	return (s);
}

t_matrix	submatrix(t_matrix a, int row, int col)
{
	t_matrix	s;
	int			i;
	int			j;
	int			si;
	int			sj;

	s = init_submatrix(a);
	if (!s.valid)
		return (s);
	si = 0;
	i = -1;
	while (++i < a.rows)
	{
		if (i == row)
			continue ;
		sj = 0;
		j = -1;
		while (++j < a.colums)
			if (j != col)
				s.array[si][sj++] = a.array[i][j];
		si++;
	}
	return (s);
}

double	minor_matrix(t_matrix m, int row, int column)
{
	t_matrix	s;
	double		determinant;

	determinant = 0.0;
	s = submatrix(m, row, column);
	if (!s.valid)
		return (0);
	if (s.rows == 2 && s.colums == 2)
		determinant = determinat_2x2(s);
	else
		determinant = det_big_matrix(s);
	return (determinant);
}
