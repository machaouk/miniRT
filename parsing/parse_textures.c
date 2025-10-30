/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_textures.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: machaouk <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/28 17:14:24 by machaouk          #+#    #+#             */
/*   Updated: 2025/10/30 01:10:47 by machaouk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../header.h"

bool	load_images(t_data *d, t_texture *img, char *file_name)
{
	int	len;

	len = ft_strlen(file_name);
	if (ft_strcmp(file_name + (len - 4), ".xpm") != 0)
		return (print_error("Texture format: bump|texture:filename\n")
			, false);
	if (img->img != NULL)
		return (print_error("Only one texture neded\n"), false);
	img->img = mlx_xpm_file_to_image(d->mlxb.mlx, file_name,
			&img->width, &img->height);
	if (!img->img)
		return (print_error("Faild to load img\n"), false);
	img->addr = mlx_get_data_addr(img->img, &img->bpp,
			&img->line_len, &img->endian);
	if (!img->addr)
		return (print_error("Failed to get img addr\n"), false);
	return (true);
}
