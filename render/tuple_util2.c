/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tuple_util2.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zelgharb <zelgharb@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/28 23:59:39 by zelgharb          #+#    #+#             */
/*   Updated: 2025/10/29 00:00:54 by zelgharb         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../header.h"

t_tuple	negate(t_tuple t)
{
	t_tuple	result;

	result.x = -t.x;
	result.y = -t.y;
	result.z = -t.z;
	result.w = t.w;
	return (result);
}

t_tuple	multiply_scalar(t_tuple t, double scalar)
{
	t_tuple	result;

	result.x = t.x * scalar;
	result.y = t.y * scalar;
	result.z = t.z * scalar;
	result.w = t.w;
	return (result);
}

t_tuple	divide_scalar(t_tuple t, double scalar)
{
	t_tuple	result;

	result.x = t.x / scalar;
	result.y = t.y / scalar;
	result.z = t.z / scalar;
	result.w = t.w;
	return (result);
}
