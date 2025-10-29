/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   matrix_util3.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zelgharb <zelgharb@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/29 00:35:15 by zelgharb          #+#    #+#             */
/*   Updated: 2025/10/29 00:35:20 by zelgharb         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../header.h"

t_matrix	multiplying_matrix(t_matrix a, t_matrix b)
{
	t_matrix	c;
	int			i;
	int			j;

	c = create_matrix(a.rows, b.colums);
	if (a.colums != b.rows)
	{
		c.valid = false;
		return (c);
	}
	i = 0;
	j = 0;
	while (i < a.rows)
	{
		j = 0;
		while (j < b.colums)
		{
			c.array[i][j] = c_scalar(a, b, i, j);
			j++;
		}
		i++;
	}
	return (c);
}

t_tuple	multi_matrix_tuple(t_matrix m, t_tuple t)
{
	t_tuple	res;

	res.x = (m.array[0][0] * t.x + m.array[0][1]
			* t.y + m.array[0][2] * t.z + m.array[0][3] * t.w);
	res.y = (m.array[1][0] * t.x + m.array[1][1]
			* t.y + m.array[1][2] * t.z + m.array[1][3] * t.w);
	res.z = (m.array[2][0] * t.x + m.array[2][1]
			* t.y + m.array[2][2] * t.z + m.array[2][3] * t.w);
	res.w = (m.array[3][0] * t.x + m.array[3][1]
			* t.y + m.array[3][2] * t.z + m.array[3][3] * t.w);
	return (res);
}
