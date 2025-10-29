/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_textures.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zelgharb <zelgharb@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/28 17:14:24 by machaouk          #+#    #+#             */
/*   Updated: 2025/10/29 21:33:12 by zelgharb         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../header.h"

bool	load_images(t_data *d, t_texture *img, char *file_name)
{
	int	len;

	printf("file %s\n", file_name);
	len = ft_strlen(file_name);
	if (ft_strcmp(file_name + (len - 4), ".xpm") != 0)
		return (print_error("Texture format: bump|texture:filename\n")
			, false);
	if (img->img != NULL)
		return (print_error("Only one texture neded"), false);
	img->img = mlx_xpm_file_to_image(d->mlxb.mlx, file_name,
			&img->width, &img->height);
	printf("herwwwe\n");
	if (!img->img)
		return (print_error(file_name), false);
	img->addr = mlx_get_data_addr(img->img, &img->bpp,
			&img->line_len, &img->endian);
	if (!img->addr)
		return (print_error(file_name), false);
	return (true);
}
