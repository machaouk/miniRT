/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   clean.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: machaouk <marvin@42.fr>                    #+#  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025-10-28 15:25:45 by machaouk          #+#    #+#             */
/*   Updated: 2025-10-28 15:25:45 by machaouk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../header.h"

int	ft_close(int keycode, t_data *d)
{
	if (keycode == ESCAPE)
	{
		printf("Window closed.\n");
		ft_clean(&d);
		exit(0);
	}
	return (0);
}

int	handle_window_close(t_data *d)
{
	printf("Window closed.\n");
	ft_clean(&d);
	exit(0);
}

void	ft_clean(t_data **data)
{
	if (*data)
	{
		if ((*data)->fd >= 0)
		{
			close((*data)->fd);
			(*data)->fd = -1;
		}
		if ((*data)->mlxb.mlx && (*data)->mlxb.img)
		{
			mlx_destroy_image((*data)->mlxb.mlx, (*data)->mlxb.img);
			(*data)->mlxb.img = NULL;
		}
		if ((*data)->mlxb.mlx && (*data)->mlxb.win)
		{
			mlx_destroy_window((*data)->mlxb.mlx, (*data)->mlxb.win);
			(*data)->mlxb.win = NULL;
		}
		if ((*data)->mlxb.mlx)
		{
			mlx_destroy_display((*data)->mlxb.mlx);
			ft_free(&(*data)->mlxb.mlx);
		}
		*data = NULL;
	}
	ft_malloc(0, -1, NULL, NULL);
}

void	print_error(char *msg)
{
	write(2, "Error\nminiRT: ", 14);
	write(2, msg, ft_strlen(msg));
}

void	ft_destroy(t_data *data, char *msg)
{
	if (msg)
		print_error(msg);
	ft_clean(&data);
	exit(1);
}
