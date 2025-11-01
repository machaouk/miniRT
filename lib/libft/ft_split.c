/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_split.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zelgharb <zelgharb@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/26 22:58:38 by zelgharb          #+#    #+#             */
/*   Updated: 2025/10/31 21:50:59 by zelgharb         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static int	m_alloc(char **tab, int position, size_t size)
{
	tab[position] = malloc(size);
	if (tab[position] == NULL)
	{
		while (0 < position)
			free(tab[--position]);
		return (1);
	}
	return (0);
}

bool	ft_del(char delimeter, char c)
{
	if (delimeter == ' ')
	{
		if (ft_isspace(c) != 0)
			return (false);
	}
	else
	{
		if (c == delimeter)
			return (false);
	}
	return (true);
}

static int	filla(char **tab, char const *s, char delimeter)
{
	size_t	len;
	int		i;

	i = 0;
	len = 0;
	while (*s && *s != '\n')
	{
		if (!ft_del(delimeter, *s) && *s)
			s++;
		while (ft_del(delimeter, *s) && *s && *s != '\n')
		{
			len++;
			s++;
		}
		if (len > 0)
		{
			if (m_alloc(tab, i, len + 1))
				return (1);
			ft_strlcpy(tab[i], s - len, len + 1);
			len = 0;
			i++;
		}
	}
	return (0);
}

static size_t	count_words(const char *str, char delimeter)
{
	size_t	i;
	size_t	count;
	size_t	del;

	i = 0;
	count = 0;
	del = 0;
	while (str[i] != '\0' && str[i] != '\n')
	{
		if (str[i] == delimeter || (delimeter == ' '
				&&ft_isspace(str[i]) != 0))
		{
			i++;
			del++;
		}
		else
		{
			count++;
			while (str[i] != '\0' && ft_del(delimeter, str[i]))
				i++;
		}
	}
	if (delimeter == ',' && del != 2 && del != 0)
		return (0);
	return (count);
}

char	**ft_split(char const *s, char c, int *lenght)
{
	size_t	counts;
	char	**tab;

	if (!s)
		return (NULL);
	counts = count_words(s, c);
	*lenght = counts;
	if (counts == 0)
		return (NULL);
	tab = malloc((counts + 1) * sizeof(char *));
	if (!tab)
		return (NULL);
	tab[counts] = NULL;
	if (filla(tab, s, c))
	{
		free(tab);
		return (NULL);
	}
	return (tab);
}
