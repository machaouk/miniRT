/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: machaouk <marvin@42.fr>                    #+#  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025-10-28 14:56:57 by machaouk          #+#    #+#             */
/*   Updated: 2025/10/28 16:17:33 by machaouk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "header.h"

void	mlx_setup(t_data *data)
{
	data->mlxb.win = mlx_new_window(data->mlxb.mlx, HSIZE, VSIZE, "miniRT");
	if (!data->mlxb.win)
		ft_destroy(data, "Error: mlx_new_window failed\n");
	data->mlxb.img = mlx_new_image(data->mlxb.mlx, HSIZE, VSIZE);
	if (!data->mlxb.img)
		ft_destroy(data, "Error: mlx_new_image failed\n");
	data->mlxb.addr = mlx_get_data_addr(data->mlxb.img, &data->mlxb.bpp,
			&data->mlxb.line_len, &data->mlxb.endian);
	if (!data->mlxb.addr)
		ft_destroy(data, "Error: mlx_get_data_addr failed\n");
}

int	main(int argc, char **argv)
{
	t_data	data;

	ft_memset(&data, 0, sizeof(t_data));
	data.mlxb.mlx = mlx_init();
	if (!data.mlxb.mlx)
		ft_destroy(&data, "Error: mlx_init failed\n");
	parse_data(&data, argc, argv);
	mlx_setup(&data);
	print_scene(data);
	render(&data);
	mlx_put_image_to_window(data.mlxb.mlx, data.mlxb.win, data.mlxb.img, 0, 0);
	printf("Window ready. Press ESC or close window to exit.\n");
	mlx_hook(data.mlxb.win, 2, 1L << 0, ft_close, &data);
	mlx_hook(data.mlxb.win, 17, 0, handle_window_close, &data);
	mlx_loop(data.mlxb.mlx);
	ft_destroy(&data, NULL);
	return (0);
}
