/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   transformation_util2.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zelgharb <zelgharb@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/28 23:50:46 by zelgharb          #+#    #+#             */
/*   Updated: 2025/10/28 23:51:46 by zelgharb         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../header.h"

t_tuple	mult_inverse_scaling(t_tuple p, double x, double y, double z)
{
	t_matrix	m;
	t_matrix	m_inverse;
	t_tuple		result;

	m = scaling(x, y, z);
	m_inverse = inverse(m);
	result = multi_matrix_tuple(m_inverse, p);
	return (result);
}
