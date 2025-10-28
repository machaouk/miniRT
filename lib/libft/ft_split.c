/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_split.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zelgharb <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/26 22:58:38 by zelgharb          #+#    #+#             */
/*   Updated: 2024/11/13 17:26:16 by zelgharb         ###   ########.fr       */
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

static int	filla(char **tab, char const *s, char delimeter)
{
	size_t	len;
	int		i;

	i = 0;
	len = 0;
	while (*s && *s != '\n')
	{
		if (*s == delimeter && *s)
			s++;
		while (*s != delimeter && *s && *s != '\n')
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
		if (str[i] == delimeter)
		{
			i++;
			del++;
		}
		else
		{
			count++;
			while (str[i] != '\0' && str[i] != delimeter)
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
