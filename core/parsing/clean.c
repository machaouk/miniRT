#include "../header.h"

void	ft_free(void **s)
{
	if (s && *s)
	{
		free(*s);
		*s = NULL;
	}
}

void	ft_destroy(t_data *d)
{
	if(d->mlxb.mlx && d->mlxb.img)
		mlx_destroy_image(d->mlxb.mlx, d->mlxb.img);
	if (d->mlxb.mlx && d->mlxb.win)
		mlx_destroy_window(d->mlxb.mlx, d->mlxb.win);
	if (d->mlxb.mlx)
	{
		mlx_destroy_display(d->mlxb.mlx);
		ft_free(&d->mlxb.mlx);
	}
	exit(0);
}
void	ft_clean(t_data *d)
{
	ft_destroy(d);
}

void	put_null(t_data *d)
{
	d->mlxb.height = 0;
	d->mlxb.width = 0;
	d->mlxb.mlx = NULL;
	d->mlxb.win = NULL;
}

int	ft_close(int keycode, t_data *d)
{
	if (keycode == ESCAPE)
	{
		ft_message("Window closed.\n");
		ft_destroy(d);
		exit(0);
	}
	return (0);
}

int	handle_window_close(t_data *d)
{
	ft_message("Window closed.\n");
	ft_destroy(d);
	return (0);
}

void	ft_message(char *msg)
{
	write(1, "Error\n", 6);
	write(1, msg, ft_strlen(msg));
	exit(0);
}

void	ft_msg_destroy(t_data *data, char *msg)
{
	if(msg)
		write(1, msg, ft_strlen(msg));
	// textures(data);
	if (data->fd)
		close(data->fd);
	ft_destroy(data);
	exit(0);
}