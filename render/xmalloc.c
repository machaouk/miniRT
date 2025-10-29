/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   xmalloc.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: machaouk <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/29 16:37:12 by machaouk          #+#    #+#             */
/*   Updated: 2025/10/29 16:39:01 by machaouk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../header.h"

void	free_list(t_list **list)
{
	t_list	*tmp;

	if (list == NULL || *list == NULL)
		return ;
	while (*list)
	{
		tmp = (*list)->next;
		if ((*list)->content)
		{
			(*list)->free_function((*list)->content);
		}
		free(*list);
		*list = tmp;
	}
	*list = NULL;
}

void	*add_list(t_list **head, size_t size)
{
	t_list	*new_node;
	t_list	*current;

	new_node = ft_calloc(1, sizeof(t_list));
	if (!new_node)
		return (NULL);
	new_node->content = ft_calloc(1, size);
	if (!new_node->content)
	{
		free(new_node);
		return (NULL);
	}
	new_node->free_function = free;
	new_node->next = NULL;
	if (*head == NULL)
		*head = new_node;
	else
	{
		current = *head;
		while (current->next)
			current = current->next;
		current->next = new_node;
	}
	return (new_node->content);
}

void	*add_node(t_list **head, void *content, void (*fun)(void *))
{
	t_list	*new_node;
	t_list	*current;

	new_node = ft_calloc(1, sizeof(t_list));
	if (!new_node)
		return (NULL);
	new_node->content = content;
	new_node->free_function = fun;
	new_node->next = NULL;
	if (*head == NULL)
		*head = new_node;
	else
	{
		current = *head;
		while (current->next)
			current = current->next;
		current->next = new_node;
	}
	return (NULL);
}

void	*ft_malloc(size_t size, int flag, void *content, void (*fun)(void *))
{
	static t_list	*list;

	if (flag == 0)
		return (add_list(&list, size));
	else if (flag == -1)
		free_list(&list);
	else if (flag == 1)
		return (add_node(&list, content, fun));
	return (NULL);
}
