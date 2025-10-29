/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   matrix.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zelgharb <zelgharb@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/29 00:12:47 by zelgharb          #+#    #+#             */
/*   Updated: 2025/10/29 00:35:26 by zelgharb         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../header.h"

void	fill_matrix_zero(t_matrix *matrix, int rows, int colums)
{
	int	i;
	int	j;

	i = 0;
	while (i < rows)
	{
		j = 0;
		while (j < colums)
		{
			matrix->array[i][j] = 0.0;
			j++;
		}
		i++;
	}
}

t_matrix	create_matrix(int rows, int colums)
{
	t_matrix	matrix;

	matrix.rows = rows;
	matrix.colums = colums;
	if (rows > 4 || colums > 4 || rows < 1 || colums < 1)
	{
		matrix.valid = false;
		fill_matrix_zero(&matrix, 4, 4);
		return (matrix);
	}
	matrix.valid = true;
	fill_matrix_zero(&matrix, rows, colums);
	return (matrix);
}

bool	comparing_matrix(t_matrix a, t_matrix b)
{
	int	i;
	int	j;

	if (a.rows != b.rows || a.colums != b.colums)
		return (false);
	i = 0;
	while (i < a.rows)
	{
		j = 0;
		while (j < a.colums)
		{
			if (scalars_equal(a.array[i][j], b.array[i][j]))
				j++;
			else
				return (false);
		}
		i++;
	}
	return (true);
}

double	c_scalar(t_matrix a, t_matrix b, int i, int j)
{
	int			k;
	double		sum;

	sum = 0;
	k = 0;
	while (k < b.colums)
	{
		sum += (a.array[i][k] * b.array[k][j]);
		k++;
	}
	return (sum);
}
